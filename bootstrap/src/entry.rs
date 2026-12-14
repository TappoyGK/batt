use crate::{Diagnostic, lower, parser};
pub fn check(source: &str) -> Result<String, Diagnostic> {
    let (ast, errors) = parser::parse(source, crate::ast::Role::Main, "");
    if let Some(e) = errors.into_iter().min_by_key(|e| (e.stage, e.offset)) {
        return Err(e);
    }
    let symbols = ast.funcs.iter().map(|f| (f.name.id.clone(), f)).collect();
    lower::compile(
        &ast.funcs[0],
        &symbols,
        &lower::Context {
            types: &crate::types::Types::standard(),
            source,
            file: "main.bt",
            summaries: &Default::default(),
        },
    )
    .map(|result| result.body)
}

#[cfg(test)]
mod tests {
    use super::*;

    fn program(value: &str) -> String {
        format!(
            "platform std:cli\r\nfn main(c:mut Cli,a:ref[text])->u8 or CliError{{return {value}}}"
        )
    }

    #[test]
    fn integer_limits() {
        check(&program("0")).unwrap();
        check(&program("255")).unwrap();
        for value in ["256", &"9".repeat(1000)] {
            let source = program(value);
            let error = check(&source).unwrap_err();
            assert_eq!(error.code, "lit.range");
            assert_eq!(error.offset, source.find(value).unwrap());
        }
    }

    #[test]
    fn comparisons_are_non_associative() {
        let ops = ["<", "<=", ">", ">=", "==", "!="];
        for first in ops {
            for second in ops {
                let prefix = format!("1 {first} 2 ");
                let source = program(&format!("{prefix}{second} 3"));
                let error = check(&source).unwrap_err();
                assert_eq!(error.code, "expr.associativity", "{source}");
                assert_eq!(error.offset, source.find(&prefix).unwrap() + prefix.len());
            }
        }
    }

    #[test]
    fn integer_width_is_checked_before_widening() {
        for op in ["+", "-", "*", "/", "%", "%%", "&", "|", "^"] {
            for (a, b) in [("u8", "u16"), ("u16", "u8"), ("i8", "u8"), ("u8", "i8")] {
                for assignment in [false, true] {
                    let (binding, expr) = if assignment {
                        ("var", format!("x {op}= y"))
                    } else {
                        ("fix", format!("fix v: i32 = x {op} y"))
                    };
                    let source = program("0").replace(
                        "return 0",
                        &format!("{binding} x: {a} = 2\nfix y: {b} = 1\n{expr}\nreturn 0"),
                    );
                    let error = check(&source).unwrap_err();
                    assert_eq!(error.code, "width.same-type", "{source}");
                    assert_eq!(
                        error.offset,
                        source.find(&expr).unwrap() + expr.find(op).unwrap()
                    );
                }
            }
        }
    }

    #[test]
    fn rejects_incomplete_programs_and_trailing_input() {
        let source = program("7");
        for end in 0..source.len() {
            assert!(
                check(&source[..end]).is_err(),
                "accepted prefix ending at {end}"
            );
        }
        assert_eq!(
            check(&(source + "\nfn")).unwrap_err().code,
            "fn.return-type"
        );
    }

    #[test]
    fn rejects_invalid_names_and_integers() {
        let source = program("7");
        assert_eq!(
            check(&source.replace("a:ref", "c:ref")).unwrap_err().code,
            "decl.duplicate"
        );
        assert_eq!(
            check(&source.replace("a:ref", "fn:ref")).unwrap_err().code,
            "src.keywords"
        );
        assert_eq!(check(&program("7x")).unwrap_err().code, "lit.integer");
    }
}
