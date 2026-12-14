mod entry;
mod lexer;

use std::env;
use std::ffi::OsStr;
use std::fs;
use std::path::Path;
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

fn check(path: &Path) -> Result<u8, String> {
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

fn main() -> ExitCode {
    let mut args = env::args_os().skip(1);
    match (args.next(), args.next(), args.next()) {
        (Some(cmd), Some(path), None) if cmd == "check" => match check(Path::new(&path)) {
            Ok(_) => ExitCode::SUCCESS,
            Err(error) => {
                eprintln!("{error}");
                ExitCode::FAILURE
            }
        },
        _ => {
            eprintln!("使い方: batt check <main.bt>");
            ExitCode::from(2)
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
