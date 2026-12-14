mod ast;
mod build;
mod entry;
mod lexer;
mod lower;
mod parser;

use std::env;
use std::ffi::OsStr;
use std::fs;
use std::path::{Path, PathBuf};
use std::process::ExitCode;

#[derive(Debug)]
struct Diagnostic {
    offset: usize,
    code: &'static str,
    message: String,
}

impl Diagnostic {
    fn new(offset: usize, code: &'static str, message: impl Into<String>) -> Self {
        Self {
            offset,
            code,
            message: message.into(),
        }
    }

    fn render(&self, path: &Path, bytes: &[u8]) -> String {
        let prefix = &bytes[..self.offset];
        let line = 1 + prefix.iter().filter(|&&ch| ch == b'\n').count();
        let column = 1 + prefix.rsplit(|&ch| ch == b'\n').next().unwrap().len();
        format!(
            "{}:{line}:{column}: error[{}]: {}",
            path.display(),
            self.code,
            self.message
        )
    }
}

fn check(path: &Path) -> Result<String, String> {
    if path.extension() != Some(OsStr::new("bt")) {
        return Err(format!(
            "{}: 入口には .bt ファイルを指定してください",
            path.display()
        ));
    }
    let bytes = fs::read(path).map_err(|e| format!("{}: {e}", path.display()))?;
    let source = std::str::from_utf8(&bytes).map_err(|e| {
        Diagnostic::new(e.valid_up_to(), "source.utf8", "UTF-8 として読めません")
            .render(path, &bytes)
    })?;
    entry::check(source).map_err(|e| e.render(path, &bytes))
}

const USAGE: &str = "使い方:
  batt check <main.bt>
  batt emit-c <main.bt> [-o DIRECTORY]
  batt build <main.bt> [-o FILE] [--cc PROGRAM]";

fn run() -> Result<(), (u8, String)> {
    let usage = || (2, USAGE.to_owned());
    let mut args = env::args_os().skip(1);
    let command = args.next().ok_or_else(usage)?;
    let mut path = None;
    let mut output = None;
    let mut cc = None;
    if command != "check" && command != "build" && command != "emit-c" {
        return Err(usage());
    }
    while let Some(arg) = args.next() {
        if arg == "-o" && command != "check" && output.is_none() {
            output = Some(PathBuf::from(args.next().ok_or_else(usage)?));
        } else if arg == "--cc" && command == "build" && cc.is_none() {
            cc = Some(args.next().ok_or_else(usage)?);
        } else if path.is_none() && !arg.as_encoded_bytes().starts_with(b"-") {
            path = Some(PathBuf::from(arg));
        } else {
            return Err(usage());
        }
    }
    let source = path.ok_or_else(usage)?;
    let generated = check(&source).map_err(|message| (1, message))?;
    if command == "check" {
        return Ok(());
    }
    let (mode, default_name) = if command == "emit-c" {
        (build::Output::Sources, source.with_extension("c-src"))
    } else {
        (
            build::Output::Executable(cc.as_deref().unwrap_or(OsStr::new("cc"))),
            source.with_extension(""),
        )
    };
    let dest = output.unwrap_or(default_name);
    build::produce(&source, &dest, &generated, mode)
        .map_err(|e| (1, format!("{}: {e}", dest.display())))
}

fn main() -> ExitCode {
    match run() {
        Ok(()) => ExitCode::SUCCESS,
        Err((code, message)) => {
            eprintln!("{message}");
            ExitCode::from(code)
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn diagnostic_columns_count_bytes_from_one() {
        let bytes = "a\r\n鈴!".as_bytes();
        let error = Diagnostic::new(bytes.len() - 1, "test", "test");
        assert_eq!(
            error.render(Path::new("x.bt"), bytes),
            "x.bt:2:4: error[test]: test"
        );
    }
}
