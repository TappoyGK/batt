//! メソッド、文字列、標準コンテナと CLI の固定 ABI。
use super::*;

// 読み取りメソッドでも引数が受け手を更新しうる場合は、引数より先に
// 受け手の値を退避する。mut 仮引数への # もこの場合に含む。
fn stable_argument(x: &Expr) -> bool {
    use Expression::*;
    match &x.kind {
        Var(_) | Bool(_) | Text(_) | Number(_) => true,
        Unary(op, a) => op != "#" && stable_argument(a),
        Cast(a, _) | Field(a, _) => stable_argument(a),
        Binary(_, a, b) | Index(a, b) => stable_argument(a) && stable_argument(b),
        _ => false,
    }
}

impl Lower<'_> {
    pub(super) fn buffer(&mut self, p: usize, cap: Option<&Expr>, x: &Expr) -> Result<Value> {
        let n = if let Some(e) = cap {
            self.expr(e, Some(&Ty::Idx))?.c
        } else {
            "0".into()
        };
        let text = self.expr(x, Some(&Ty::Text))?;
        let v = self.temp(Ty::Buffer, format!("batt_buffer(ctx,{n},{})", text.c));
        self.allocated(&v.c, p);
        Ok(v)
    }
    pub(super) fn template(
        &mut self,
        parts: &[Expr],
        p: usize,
        buf: Option<&Value>,
    ) -> Result<Value> {
        let mut values = vec![];
        for x in parts {
            let v = self.expr(x, None)?;
            let s=match v.ty{
 Ty::Text=>v,
 Ty::Bool=>self.temp(Ty::Text,format!("{} ? (BattText){{(const uint8_t*)\"true\",4}} : (BattText){{(const uint8_t*)\"false\",5}}",v.c)),
 Ty::Idx|Ty::Int(..)=>{let data=self.fresh();self.line(format!("char {data}[32];"));self.temp(Ty::Text,format!("batt_decimal({data}+32,(__int128){})",v.c))}
 _=>return Err(Diagnostic::new(x.pos,"text.interpolation","expected an integer, bool or text"))};
            values.push(s)
        }
        let result = if let Some(b) = buf {
            b.clone()
        } else {
            self.temp(Ty::Buffer, "{0}".into())
        };
        for v in values {
            self.line(format!(
                "batt_append(ctx,&({}),({}).data,({}).len,1);",
                result.c, v.c, v.c
            ))
        }
        if buf.is_some() {
            return Ok(Value::void());
        }
        let t = self.temp(Ty::Text, format!("{{{0}.data,{0}.len}}", result.c));
        if parts.iter().all(Expr::constant) {
            let c = self.fresh();
            self.line(format!("void *{c}=batt_static(ctx,{}.len,1);", t.c));
            self.line(format!(
                "for(size_t j=0;j<{0}.len;++j)((uint8_t*){1})[j]={0}.data[j]; {0}.data={1};",
                t.c, c
            ))
        } else {
            self.allocated(&t.c, p)
        }
        Ok(t)
    }
    pub(super) fn decode_utf8(
        &mut self,
        args: &[Expr],
        p: usize,
        handled: bool,
    ) -> Result<Attempt> {
        let [x] = args else {
            return Err(Diagnostic::new(p, "fn.call", "expected one byte array"));
        };
        if !handled {
            return Err(Diagnostic::new(
                p,
                "err.must-handle",
                "handle Utf8Error with or or match",
            ));
        }
        let bytes = self.expr(x, Some(&Ty::Slice(false, Box::new(Ty::U8))))?;
        let offset = self.temp(
            Ty::Idx,
            format!("batt_utf8_error(({0}).data,({0}).len)", bytes.c),
        );
        let err = self.temp(
            Ty::Data("Utf8Error".into()),
            format!("{{.tag=0,.f0={}}}", offset.c),
        );
        let failed = self.temp(Ty::Bool, format!("{} != SIZE_MAX", offset.c));
        let value = self.temp(
            Ty::Text,
            format!(
                "{} ? (BattText){{0}} : batt_copy_text(ctx,{})",
                failed.c, bytes.c
            ),
        );
        self.allocated(&value.c, p);
        Ok(Attempt {
            value,
            failure: Some((failed.c, err)),
        })
    }
    pub(super) fn method(
        &mut self,
        x: &Expr,
        n: &Name,
        w: bool,
        args: &[Expr],
        handled: bool,
    ) -> Result<Attempt> {
        let p = n.pos;
        let recv = if w {
            self.place(x)?
        } else if args.iter().all(stable_argument) {
            self.read_location(x)?
        } else {
            self.expr(x, None)?
        };
        let c = &recv.c;
        if w && let Some(a) = &self.arena.forbidden_write {
            let a = a.replace(['(', ')'], "");
            let b = c.replace(['(', ')'], "");
            if a == b || a.starts_with(&format!("{b}.")) || b.starts_with(&format!("{a}.")) {
                return Err(Diagnostic::new(
                    p,
                    "assign.rhs-write",
                    "receiver overlaps the assignment target",
                ));
            }
        }
        if recv.ty == Ty::Cli {
            return self.cli(c, n, args, handled);
        }
        let list = if let Ty::Data(id) = &recv.ty {
            self.types.lists.get(id).cloned()
        } else {
            None
        };
        let v = match (&recv.ty, w, n.id.as_str(), args) {
            (Ty::Buffer, false, "hash", []) => {
                return Err(Diagnostic::new(
                    p,
                    "value.hash",
                    "cannot hash a TextBuf (use buf.text().hash())",
                ));
            }
            (Ty::Text, false, "bytes", []) => {
                let r = self.temp(
                    Ty::Slice(false, Box::new(Ty::U8)),
                    format!("{{(void*)({c}).data,({c}).len}}"),
                );
                self.facts.same(&len(&r), &len(&recv), 0);
                self.inherit(&r.c, c);
                r
            }
            (Ty::Buffer, false, "text", []) => {
                let t = self.temp(Ty::Text, format!("{{({c}).data,({c}).len}}"));
                self.inherit(&t.c, c);
                t
            }
            (Ty::Buffer, true, "add", [arg]) => {
                let dest = self.arena.targets.get(c).cloned().unwrap_or_default();
                self.outlives(p, &arena::Origins::from([self.here()]), &dest)?;
                if let Expression::Template(parts) = &arg.kind {
                    self.template(parts, p, Some(&recv))?;
                } else {
                    let text = self.expr(arg, Some(&Ty::Text))?;
                    self.line(format!(
                        "batt_append(ctx,&({c}),({0}).data,({0}).len,1);",
                        text.c
                    ))
                }
                self.mark(c, &self.here());
                Value::void()
            }
            (_, false, "view", []) if list.is_some() => {
                let v = self.temp(
                    Ty::Slice(false, Box::new(list.unwrap())),
                    format!("{{({c}).data,({c}).len}}"),
                );
                self.inherit(&v.c, c);
                v
            }
            (_, true, "push", [arg]) if list.is_some() => {
                if matches!(&arg.kind,Expression::Unary(op,_) if op=="#") {
                    return Err(Diagnostic::new(
                        arg.pos,
                        "fn.mut-argument",
                        "Item is a value parameter",
                    ));
                }
                let item = self.expr(arg, list.as_ref())?;
                let item = self.captured(&item);
                let mut from = self.origins(&item.c);
                from.insert(self.here());
                self.outlives(
                    p,
                    &from,
                    &self.arena.targets.get(c).cloned().unwrap_or_default(),
                )?;
                self.arena
                    .origins
                    .entry(c.clone())
                    .or_default()
                    .extend(from);
                self.line(format!(
                    "batt_append(ctx,&({c}),&{0},1,sizeof({0}));",
                    item.c
                ));
                Value::void()
            }
            (_, false, "hash", []) => {
                let h = match recv.ty {
                    Ty::Text => format!("batt_hash({c})"),
                    Ty::Int(..) | Ty::Idx | Ty::Bool => format!("(uint64_t){c}"),
                    Ty::Data(_) if self.types.get(&recv.ty, self.module, p)?.plain() => {
                        format!("(uint64_t)({c}).tag")
                    }
                    _ => return Err(Diagnostic::new(p, "value.hash", "type is not hashable")),
                };
                self.temp(Ty::Int(false, 64), h)
            }
            (Ty::Data(id), _, _, _) => {
                let method = Name {
                    pos: p,
                    id: format!("{id}.{}", n.id),
                };
                return self.function_call(&method, args, p, handled, Some((w, recv)));
            }
            _ => {
                return Err(Diagnostic::new(
                    p,
                    "method.call",
                    "unknown method, invalid marker or argument count",
                ));
            }
        };
        Ok(Attempt::ok(v))
    }
    fn cli(&mut self, receiver: &str, n: &Name, args: &[Expr], handled: bool) -> Result<Attempt> {
        let p = n.pos;
        if !handled {
            return Err(Diagnostic::new(
                p,
                "err.must-handle",
                "handle CliError with or or match",
            ));
        }
        let bytes = Ty::Slice(false, Box::new(Ty::U8));
        let texts = Ty::Slice(false, Box::new(Ty::Text));
        let name = n.id.as_str();
        let (params, ret) = match name {
            "read_file" => (vec![Ty::Text], Ty::Slice(true, Box::new(Ty::U8))),
            "read_text" | "temp_dir" => (vec![Ty::Text], Ty::Text),
            "list_dir" => (
                vec![Ty::Text],
                Ty::Slice(false, Box::new(Ty::Data("DirEntry".into()))),
            ),
            "write_file" => (vec![Ty::Text, bytes], Ty::Void),
            "replace" | "write_text" => (vec![Ty::Text, Ty::Text], Ty::Void),
            "stdout" | "stderr" | "remove" => (vec![Ty::Text], Ty::Void),
            "run" => (vec![Ty::Text, texts], Ty::Data("Exit".into())),
            _ => return Err(Diagnostic::new(p, "method.call", "unknown Cli method")),
        };
        if args.len() != params.len() {
            return Err(Diagnostic::new(p, "fn.call", "wrong number of arguments"));
        }
        let mut actual = vec![];
        for (x, t) in args.iter().zip(params) {
            actual.push(self.expr(x, Some(&t))?.c)
        }
        let a = &actual[0];
        let b = actual.get(1).map_or("", String::as_str);
        let io = format!("&({receiver})");
        let result = if ret == Ty::Void {
            Value::void()
        } else {
            self.temp(ret, "{0}".into())
        };
        let dest = &result.c;
        let tmp = self.fresh();
        let call = match name {
            "read_file" | "read_text" => {
                self.line(format!("BattSlice {tmp}={{0}};"));
                format!("batt_read(ctx,{io},{a},{},&{tmp})", name == "read_text")
            }
            "write_file" => format!("batt_write(ctx,{io},{a},{b})"),
            "write_text" => {
                format!("batt_write(ctx,{io},{a},(BattSlice){{(void*)({b}).data,({b}).len}})")
            }
            "stdout" | "stderr" => format!("batt_print({io},{},{a})", name == "stderr"),
            "temp_dir" => format!("batt_temp_dir(ctx,{io},{a},&{dest})"),
            "remove" => format!("batt_remove(ctx,{io},{a})"),
            "replace" => format!("batt_replace(ctx,{io},{a},{b})"),
            "run" => {
                self.line(format!("BattExit {tmp}={{0}};"));
                format!("batt_run(ctx,{io},{a},{b},&{tmp})")
            }
            "list_dir" => {
                self.line(format!("BattSlice {tmp}={{0}};"));
                format!("batt_list_dir(ctx,{io},{a},&{tmp})")
            }
            _ => unreachable!(),
        };
        let status = self.temp(Ty::U8, call);
        let failed = self.temp(Ty::Bool, format!("{} != 0", status.c));
        let err = self.temp(
            Ty::Data("CliError".into()),
            format!("{{.tag=(uint8_t)({}-1)}}", status.c),
        );
        match name{
 "read_text"=>self.line(format!("{dest}=(BattText){{{tmp}.data,{tmp}.len}};")),
 "read_file"=>self.line(format!("{dest}={tmp};")),
 "run"=>self.line(format!("{dest}.tag={tmp}.kind; if ({dest}.tag) {dest}.f1={tmp}.value; else {dest}.f0={tmp}.value;")),
 "list_dir"=>self.line(format!("{dest}=(BattSlice){{batt_alloc(ctx,{tmp}.len,sizeof(t_DirEntry)),{tmp}.len}}; for(size_t j=0;j<{tmp}.len;j++){{BattEntry e=((BattEntry*){tmp}.data)[j]; ((t_DirEntry*){dest}.data)[j]=(t_DirEntry){{e.name,{{e.kind}}}};}}")),
 _=>()
 }
        if self.types.carries(&result.ty) {
            self.allocated(dest, p)
        }
        Ok(Attempt {
            value: result,
            failure: Some((failed.c, err)),
        })
    }
}
