//! batt の引数と終了状態を管理し、ソース診断を整形する。
mod ast;
mod build;
mod lexer;
mod lower;
mod parser;
mod project;
mod types;

use std::env;
use std::ffi::OsStr;
use std::path::{Path, PathBuf};
use std::process::ExitCode;

#[derive(Clone, Copy, Debug, PartialEq, Eq, PartialOrd, Ord)]
enum Stage {
    Lexical,
    Syntax,
    Declaration,
    Body,
    Lifetime,
}

#[derive(Debug)]
struct Diagnostic {
    stage: Stage,
    offset: usize,
    code: &'static str,
    message: String,
}

impl Diagnostic {
    fn new(offset: usize, code: &'static str, message: impl Into<String>) -> Self {
        Self {
            stage: if matches!(
                code,
                "arena.return-lifetime"
                    | "arena.return-origin"
                    | "arena.store"
                    | "arena.store-target"
                    | "arena.call-store"
                    | "arena.failure"
            ) {
                Stage::Lifetime
            } else {
                Stage::Body
            },
            offset,
            code,
            message: message.into(),
        }
    }

    fn at(mut self, stage: Stage) -> Self {
        self.stage = stage;
        self
    }

    fn lexical(offset: usize, code: &'static str, message: impl Into<String>) -> Self {
        Self::new(offset, code, message).at(Stage::Lexical)
    }

    fn declaration(offset: usize, code: &'static str, message: impl Into<String>) -> Self {
        Self::new(offset, code, message).at(Stage::Declaration)
    }

    fn render(&self, path: &Path, bytes: &[u8]) -> String {
        let offset = self.offset.min(bytes.len());
        let prefix = &bytes[..offset];
        let line = 1 + prefix.iter().filter(|&&ch| ch == b'\n').count();
        let row = String::from_utf8_lossy(prefix.rsplit(|&ch| ch == b'\n').next().unwrap());
        let column = row.chars().count() + 1;
        let tail = String::from_utf8_lossy(&bytes[offset..]);
        let rest = tail.split(['\r', '\n']).next().unwrap_or("");
        let width = rest
            .chars()
            .take_while(|c| c.is_ascii_alphanumeric() || *c == '_')
            .count()
            .max(1);
        let pad: String = row
            .chars()
            .map(|c| if c == '\t' { '\t' } else { ' ' })
            .collect();
        let indent = " ".repeat(line.to_string().len());
        format!(
            "{}:{line}:{column}: {} [{}]\n{indent} |\n{line} | {row}{rest}\n{indent} | {pad}{}",
            path.display(),
            self.message,
            self.code,
            "^".repeat(width)
        )
    }
}

const USAGE: &str = "Usage:
  batt check INPUT
  batt emit-c INPUT -o DIRECTORY
  batt build INPUT -o OUTPUT [--cc PATH] [-O0|-O2] [--force]
  batt --version
  batt --help

Options:
  -o PATH     Output path (required for build and emit-c)
  --cc PATH   C compiler (default cc on PATH)
  -O0, -O2    Optimization (default -O0)
  --force     Replace an existing regular output file
  --          Treat remaining arguments as filenames";

fn run() -> Result<(), (u8, String)> {
    let usage = || {
        (
            2,
            format!("batt: invalid command line [tool.usage]\n{USAGE}"),
        )
    };
    let mut args = env::args_os().skip(1).peekable();
    let command = args.next().ok_or_else(usage)?;
    if command == "--version" && args.peek().is_none() {
        println!("batt v{}", env!("CARGO_PKG_VERSION"));
        return Ok(());
    }
    let build = command == "build";
    let emit = command == "emit-c";
    if (command == "--help" && args.peek().is_none())
        || ((build || emit || command == "check")
            && args.len() == 1
            && args.peek().is_some_and(|a| a == "--help"))
    {
        println!("{USAGE}");
        return Ok(());
    }
    if !build && !emit && command != "check" {
        return Err(usage());
    }
    let (mut path, mut output, mut cc, mut opt) = (None, None, None, None);
    let (mut raw, mut force) = (false, false);
    while let Some(arg) = args.next() {
        let mut value = || {
            args.next()
                .filter(|v| !v.is_empty() && !v.as_encoded_bytes().starts_with(b"-"))
                .ok_or_else(usage)
        };
        if !raw && arg == "--" {
            raw = true
        } else if !raw && arg == "-o" && (build || emit) && output.is_none() {
            output = Some(PathBuf::from(value()?))
        } else if !raw && arg == "--cc" && build && cc.is_none() {
            cc = Some(value()?)
        } else if !raw && arg == "--force" && build && !force {
            force = true
        } else if !raw && (arg == "-O2" || arg == "-O0") && build && opt.is_none() {
            opt = Some(arg == "-O2")
        } else if path.is_none() && (raw || !arg.as_encoded_bytes().starts_with(b"-")) {
            path = Some(PathBuf::from(arg))
        } else {
            return Err(usage());
        }
    }
    let source = path.ok_or_else(usage)?;
    if (build || emit) && output.is_none() {
        return Err(usage());
    }
    if source.extension() != Some(OsStr::new("bt")) {
        return Err((2, "batt: expected a .bt file [tool.input]".into()));
    }
    let (generated, inputs) = project::compile(&source).map_err(|s| {
        if s.contains("\n  ") || s.contains(" |\n") {
            (1, s)
        } else {
            (2, format!("batt: {s} [tool.input]"))
        }
    })?;
    let Some(dest) = output else { return Ok(()) };
    let mode = if emit {
        build::Output::Sources
    } else {
        build::Output::Executable {
            cc: cc.as_deref().unwrap_or(OsStr::new("cc")),
            force,
            opt: opt.unwrap_or(false),
        }
    };
    build::produce(&inputs, &dest, &generated, mode).map_err(|e| {
        (
            if e.kind() == std::io::ErrorKind::InvalidData {
                4
            } else {
                2
            },
            format!("batt: {}: {e} [tool.output]", dest.display()),
        )
    })
}

fn main() -> ExitCode {
    // 仕様の最大入れ子をデバッグビルドでも解析するためにスタックを確保する。
    match std::thread::Builder::new()
        .stack_size(64 << 20)
        .spawn(run)
        .ok()
        .and_then(|handle| handle.join().ok())
    {
        Some(Ok(())) => ExitCode::SUCCESS,
        Some(Err((code, msg))) => {
            eprintln!("{msg}");
            ExitCode::from(code)
        }
        None => ExitCode::from(3),
    }
}

#[cfg(test)]
mod entry;
#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn diagnostic_counts_unicode_scalars() {
        let bytes = "a\r\n鈴!".as_bytes();
        let error = Diagnostic::new(bytes.len() - 1, "test", "test");
        assert!(
            error
                .render(Path::new("x.bt"), bytes)
                .starts_with("x.bt:2:2: test [test]\n")
        );
    }
}
