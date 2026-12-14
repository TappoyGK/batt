use crate::{Diagnostic, lower, parser};
pub fn check(source: &str) -> Result<String, Diagnostic> {
    let ast = parser::parse(source, crate::ast::Role::Main, "")?;
    let symbols = ast.funcs.iter().map(|f| (f.name.id.clone(), f)).collect();
    lower::compile(&ast.funcs[0], &symbols)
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
    fn rejects_incomplete_programs_and_trailing_input() {
        let source = program("7");
        for end in 0..source.len() {
            assert!(
                check(&source[..end]).is_err(),
                "accepted prefix ending at {end}"
            );
        }
        assert_eq!(check(&(source + "\nfn")).unwrap_err().code, "parse.fn");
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
            "entry.parameter"
        );
        assert_eq!(check(&program("7x")).unwrap_err().code, "lit.integer");
    }
}
