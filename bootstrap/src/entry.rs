use crate::Diagnostic;
use crate::lexer::{Kind, Lexer, Token};

struct Entry<'a> {
    io: Token<'a>,
    args: Token<'a>,
    returned: Token<'a>,
}

fn expect(lexer: &mut Lexer<'_>, text: &str, code: &'static str) -> Result<(), Diagnostic> {
    let token = lexer.next()?;
    if token.text != text {
        return Err(Diagnostic::new(
            token.start,
            code,
            format!("ここには '{text}' が必要です"),
        ));
    }
    Ok(())
}

fn parameter<'a>(lexer: &mut Lexer<'a>, ty: &[&str]) -> Result<Token<'a>, Diagnostic> {
    let name = lexer.next()?;
    if name.kind != Kind::Word
        || matches!(
            name.text,
            "platform"
                | "fn"
                | "mut"
                | "ref"
                | "or"
                | "return"
                | "text"
                | "u8"
                | "Cli"
                | "CliError"
        )
    {
        return Err(Diagnostic::new(
            name.start,
            "entry.parameter",
            "仮引数の名前が必要です",
        ));
    }
    expect(lexer, ":", "entry.signature")?;
    for part in ty {
        expect(lexer, part, "entry.signature")?;
    }
    Ok(name)
}

fn parse(source: &str) -> Result<Entry<'_>, Diagnostic> {
    let mut lexer = Lexer::new(source);
    for part in ["platform", "std", ":", "cli"] {
        expect(&mut lexer, part, "entry.platform")?;
    }
    expect(&mut lexer, "fn", "entry.main")?;
    expect(&mut lexer, "main", "entry.main")?;
    expect(&mut lexer, "(", "entry.signature")?;
    let io = parameter(&mut lexer, &["mut", "Cli"])?;
    expect(&mut lexer, ",", "entry.signature")?;
    let args = parameter(&mut lexer, &["ref", "[", "text", "]"])?;
    for part in [")", "->", "u8", "or", "CliError"] {
        expect(&mut lexer, part, "entry.signature")?;
    }
    expect(&mut lexer, "{", "parse.body")?;
    expect(&mut lexer, "return", "parse.return")?;
    let returned = lexer.next()?;
    if returned.kind != Kind::Integer {
        return Err(Diagnostic::new(
            returned.start,
            "parse.return",
            "この版で返せる値は10進整数リテラルだけです",
        ));
    }
    expect(&mut lexer, "}", "parse.body")?;
    let end = lexer.next()?;
    if end.kind != Kind::End {
        return Err(Diagnostic::new(
            end.start,
            "parse.trailing",
            "この版では main の後に宣言や文を書けません",
        ));
    }
    Ok(Entry { io, args, returned })
}

pub fn check(source: &str) -> Result<u8, Diagnostic> {
    let entry = parse(source)?;
    if entry.io.text == entry.args.text {
        return Err(Diagnostic::new(
            entry.args.start,
            "name.duplicate",
            "仮引数の名前が重複しています",
        ));
    }
    entry.returned.text.parse().map_err(|_| {
        Diagnostic::new(
            entry.returned.start,
            "int.range",
            "戻り値が u8 の範囲（0〜255）を超えています",
        )
    })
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
        assert_eq!(check(&program("0")).unwrap(), 0);
        assert_eq!(check(&program("255")).unwrap(), 255);
        for value in ["256", &"9".repeat(1000)] {
            let source = program(value);
            let error = check(&source).unwrap_err();
            assert_eq!(error.code, "int.range");
            assert_eq!(error.offset, source.find(value).unwrap());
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
        assert_eq!(check(&(source + " fn")).unwrap_err().code, "parse.trailing");
    }

    #[test]
    fn rejects_invalid_names_and_integers() {
        let source = program("7");
        assert_eq!(
            check(&source.replace("a:ref", "c:ref")).unwrap_err().code,
            "name.duplicate"
        );
        assert_eq!(
            check(&source.replace("a:ref", "fn:ref")).unwrap_err().code,
            "entry.parameter"
        );
        assert_eq!(check(&program("7x")).unwrap_err().code, "lex.number");
    }
}
