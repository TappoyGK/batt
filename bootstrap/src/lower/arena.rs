//! 値に含まれる参照の由来と、実体への書き込み先を区別して追跡する。
use super::*;
use std::collections::BTreeSet;
pub(super) type Origins = BTreeSet<String>;
#[derive(Default, Clone, PartialEq, Eq)]
pub struct Summary {
    pub returns: Origins,
    pub stores: BTreeSet<(String, String)>,
}
#[derive(Default)]
pub(super) struct Arena {
    pub scopes: Vec<(String, bool, usize)>,
    pub current: usize,
    pub depth: usize,
    pub origins: BTreeMap<String, Origins>,
    pub targets: BTreeMap<String, Origins>,
    pub indirect: Origins,
    pub retained: bool,
    pub readonly: Origins,
    pub summary: Summary,
    pub loop_depth: Vec<usize>,
    pub forbidden_write: Option<String>,
}
fn level(s: &str) -> usize {
    s.strip_prefix('@')
        .and_then(|s| s.parse().ok())
        .unwrap_or(0)
}
impl Lower<'_> {
    pub(super) fn here(&self) -> String {
        if self.arena.current == 0 {
            "here".into()
        } else {
            format!("@{}", self.arena.current)
        }
    }
    pub(super) fn allocated(&mut self, c: &str, p: usize) {
        let origin = self.here();
        self.arena
            .origins
            .entry(c.into())
            .or_default()
            .insert(origin);
        if !self.arena.retained
            && let Some(&depth) = self.arena.loop_depth.last()
            && self.arena.current <= depth
        {
            self.warn(
                p,
                "arena.loop-allocation",
                "allocation may accumulate over loop iterations",
            )
        }
    }
    pub(super) fn mark(&mut self, c: &str, s: &str) {
        self.arena
            .origins
            .entry(c.into())
            .or_default()
            .insert(s.into());
    }
    pub(super) fn origins(&self, c: &str) -> Origins {
        self.arena.origins.get(c).cloned().unwrap_or_default()
    }
    pub(super) fn inherit(&mut self, c: &str, from: &str) {
        let val = self.origins(from);
        self.arena.origins.entry(c.into()).or_default().extend(val);
        if self.arena.indirect.contains(from) {
            self.arena.indirect.insert(c.into());
        }
        if self.arena.readonly.contains(from) {
            self.arena.readonly.insert(c.into());
        }
    }
    pub(super) fn target(&mut self, c: &str, from: &str) {
        let mut targets = self.origins(from);
        targets.retain(|s| !s.starts_with('!'));
        if self.arena.indirect.contains(from)
            && targets.iter().any(|s| !s.starts_with('@') && s != "here")
        {
            targets.insert("*".into());
        }
        self.arena.targets.insert(c.into(), targets);
    }
    pub(super) fn region(&mut self, p: usize, commit: bool, body: &Block) -> Result<bool> {
        let old = self.arena.current;
        if commit {
            if self.arena.scopes.last().is_none_or(|t| t.1) {
                return Err(Diagnostic::new(
                    p,
                    "arena.commit",
                    "expected an enclosing uncommitted scratch block",
                ));
            }
            self.arena.current = self.arena.scopes.last().unwrap().2;
        } else {
            self.arena.depth += 1;
            self.arena.current = self.arena.depth
        }
        let scope = self.fresh();
        let previous = self.fresh();
        self.line("{");
        let arg = if commit {
            "NULL".into()
        } else {
            self.line(format!("BattRegion {scope};"));
            format!("&{scope}")
        };
        self.line(format!("BattRegion *{previous}=batt_region(ctx,{arg});"));
        self.arena.scopes.push((previous, commit, old));
        let exits = self.block(body)?;
        self.cleanup(self.arena.scopes.len() - 1);
        self.arena.scopes.pop();
        self.arena.current = old;
        if !commit {
            self.arena.depth -= 1
        }
        self.line("}");
        Ok(exits)
    }
    pub(super) fn cleanup(&mut self, n: usize) {
        for i in (n..self.arena.scopes.len()).rev() {
            self.line(format!("batt_leave(ctx,{});", self.arena.scopes[i].0))
        }
    }
    pub(super) fn outlives(&mut self, p: usize, from: &Origins, to: &Origins) -> Result<()> {
        for dest in to {
            for origin in from {
                let source = origin.trim_start_matches('!');
                let rel = (source.to_owned(), dest.clone());
                if source == dest && dest != "*" && (source.starts_with('@') || source == "here") {
                    continue;
                }
                if level(source) > level(dest)
                    || dest == "*"
                    || (!dest.starts_with('@')
                        && dest != "here"
                        && self.contract.public
                        && !self.contract.stores.contains(&rel))
                {
                    return Err(Diagnostic::new(
                        p,
                        if dest == "*" {
                            "arena.store-target"
                        } else {
                            "arena.store"
                        },
                        format!(
                            "reference from {origin} may outlive its arena when stored in {dest}, check stores {source} -> {dest}"
                        ),
                    ));
                }
                if !dest.starts_with('@') && dest != "here" {
                    self.arena.summary.stores.insert(rel);
                }
            }
        }
        Ok(())
    }
    pub(super) fn store_at(&mut self, p: usize, target: &Value, v: &Value) -> Result<()> {
        if self.types.carries(&v.ty) {
            let dest = self
                .arena
                .targets
                .get(&target.c)
                .cloned()
                .unwrap_or_default();
            self.outlives(p, &self.origins(&v.c), &dest)?;
        }
        self.inherit(&target.c, &v.c);
        Ok(())
    }
    pub(super) fn returning(&mut self, p: usize, v: &Value) -> Result<()> {
        if !self.types.carries(&v.ty) {
            return Ok(());
        }
        for origin in self.origins(&v.c) {
            let s = origin.trim_start_matches('!');
            if level(s) > 0 || self.contract.public && !self.contract.returns.iter().any(|r| r == s)
            {
                return Err(Diagnostic::new(
                    p,
                    if level(s) > 0 {
                        "arena.return-lifetime"
                    } else {
                        "arena.return-origin"
                    },
                    format!(
                        "returned value contains a reference from {origin} outside its lifetime or declared returns clause"
                    ),
                ));
            }
            self.arena.summary.returns.insert(s.into());
        }
        Ok(())
    }
    pub(super) fn call_origins(
        &mut self,
        p: usize,
        f: &Func,
        args: &[Value],
        v: &Value,
        err: Option<&Value>,
    ) -> Result<()> {
        let mut map = BTreeMap::new();
        map.insert("here".to_owned(), Origins::from([self.here()]));
        for ((n, _), a) in f.params.iter().zip(args) {
            map.insert(n.id.clone(), self.origins(&a.c));
        }
        let summary = if f.contract.public {
            Summary {
                returns: f.contract.returns.iter().cloned().collect(),
                stores: f.contract.stores.iter().cloned().collect(),
            }
        } else {
            self.summaries.get(&f.name.id).cloned().unwrap_or_default()
        };
        for (s, d) in &summary.stores {
            let from = map.get(s).cloned().unwrap_or_default();
            let mut dest = map.get(d).cloned().unwrap_or_default();
            dest.retain(|x| !x.starts_with('!'));
            self.outlives(p, &from, &dest)?;
        }
        for r in std::iter::once(v).chain(err) {
            if !self.types.carries(&r.ty) {
                continue;
            }
            for source in &summary.returns {
                if let Some(values) = map.get(source) {
                    for x in values {
                        self.mark(&r.c, x)
                    }
                }
            }
            if self.arena.current > 0 && (!self.origins(&r.c).is_empty() || r.ty != Ty::Text) {
                self.mark(&r.c, &format!("!{}", self.here()))
            }
        }
        Ok(())
    }
}
