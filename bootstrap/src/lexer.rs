//! ソースを位置付きの字句に分け、[src.line-continuation] と [lit.integer] を検査する。
use crate::Diagnostic;

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Kind {
    Word,
    Integer,
    String,
    Symbol,
    End,
    Newline,
}

#[derive(Debug, Clone, Copy)]
pub struct Token<'a> {
    pub kind: Kind,
    pub text: &'a str,
    pub start: usize,
}

pub struct Lexer<'a> {
    source: &'a str,
    pos: usize,
    group: Vec<u8>,
    continued: bool,
}

impl<'a> Lexer<'a> {
    pub fn new(source: &'a str) -> Self {
        Self {
            source,
            pos: 0,
            group: vec![],
            continued: true,
        }
    }

    pub fn at(source: &'a str, pos: usize) -> Self {
        Self {
            pos,
            ..Self::new(source)
        }
    }
    pub fn skip_to(&mut self, pos: usize) {
        self.pos = pos
    }
    pub fn next(&mut self) -> Result<Token<'a>, Diagnostic> {
        let bytes = self.source.as_bytes();
        let mut nl = None;
        while let Some(&ch) = bytes.get(self.pos) {
            match ch {
                b' ' | b'\t' => (),
                b'\r' if bytes.get(self.pos + 1) == Some(&b'\n') => (),
                b'\r' => {
                    return Err(Diagnostic::lexical(
                        self.pos,
                        "src.newline",
                        "unexpected carriage return",
                    ));
                }
                b'\n' => {
                    nl.get_or_insert(self.pos);
                }
                _ => break,
            }
            self.pos += 1;
        }
        if let Some(start) = nl
            && !self.continued
            && !matches!(self.group.last(), Some(b'(' | b'['))
        {
            return Ok(Token {
                kind: Kind::Newline,
                text: "\n",
                start,
            });
        }
        let start = self.pos;
        let Some(&first) = bytes.get(start) else {
            return Ok(Token {
                kind: Kind::End,
                text: "",
                start,
            });
        };
        self.pos += 1;
        let kind = match first {
            b'"' => {
                self.pos = string_end(bytes, start, 0)?;
                Kind::String
            }
            b'a'..=b'z' | b'A'..=b'Z' | b'_' => {
                while bytes
                    .get(self.pos)
                    .is_some_and(|b| b.is_ascii_alphanumeric() || *b == b'_')
                {
                    self.pos += 1;
                }
                Kind::Word
            }
            b'0'..=b'9' => {
                while bytes
                    .get(self.pos)
                    .is_some_and(|b| b.is_ascii_alphanumeric() || *b == b'_')
                {
                    self.pos += 1;
                }
                let (digits, base) = digits(&self.source[start..self.pos]);
                if digits
                    .split('_')
                    .any(|part| part.is_empty() || !part.chars().all(|c| c.is_digit(base)))
                    || bytes.get(self.pos) == Some(&b'.')
                        && bytes.get(self.pos + 1).is_some_and(u8::is_ascii_digit)
                {
                    return Err(Diagnostic::lexical(
                        start,
                        "lit.integer",
                        "invalid integer literal",
                    ));
                }
                Kind::Integer
            }
            b'(' | b')' | b'{' | b'}' | b'[' | b']' | b',' | b':' | b'+' | b'-' | b'*' | b'/'
            | b'%' | b'&' | b'|' | b'^' | b'!' | b'~' | b'<' | b'>' | b'=' | b'.' | b'#' | b'@'
            | b';' => {
                for op in [
                    ">>>=", ">>>", ">>=", "<<=", "%%=", "..<", "..=", "->", "=>", "==", "!=", "<=",
                    ">=", "&&", "||", "<<", ">>", "%%", "+=", "-=", "*=", "/=", "%=", "&=", "|=",
                    "^=", ".*",
                ] {
                    if self.source[start..].starts_with(op) {
                        self.pos = start + op.len();
                        break;
                    }
                }
                match first {
                    b'(' | b'[' | b'{' => self.group.push(first),
                    b')' | b']' | b'}' => {
                        self.group.pop();
                    }
                    _ => (),
                }
                if matches!(&self.source[start..self.pos], "..<" | "..=")
                    && (start == 0
                        || bytes[start - 1].is_ascii_whitespace()
                        || bytes.get(self.pos).is_none_or(u8::is_ascii_whitespace))
                {
                    return Err(Diagnostic::lexical(
                        start,
                        "for.range-spacing",
                        "range bounds must touch the operator",
                    ));
                }
                Kind::Symbol
            }
            _ => {
                let ch = self.source[start..].chars().next().unwrap();
                self.pos = start + ch.len_utf8();
                return Err(Diagnostic::lexical(
                    start,
                    "syntax.grammar",
                    format!("unexpected character {ch:?}"),
                ));
            }
        };
        let word = &self.source[start..self.pos];
        self.continued = matches!(word, "=" | "or" | "as" | "&&" | "||")
            || is_comparison(word)
            || is_math(word)
            || compound(word).is_some();
        Ok(Token {
            kind,
            text: &self.source[start..self.pos],
            start,
        })
    }
}

pub fn digits(raw: &str) -> (&str, u32) {
    for (prefix, base) in [("0b", 2), ("0x", 16), ("0o", 8)] {
        if let Some(s) = raw.strip_prefix(prefix) {
            return (s, base);
        }
    }
    (raw, 10)
}

pub fn is_comparison(op: &str) -> bool {
    matches!(op, "==" | "!=" | "<" | "<=" | ">" | ">=")
}

pub fn is_math(op: &str) -> bool {
    matches!(
        op,
        "+" | "-" | "*" | "/" | "%" | "%%" | "&" | "|" | "^" | "<<" | ">>" | ">>>"
    )
}
pub fn compound(op: &str) -> Option<&str> {
    op.strip_suffix('=').filter(|s| is_math(s))
}

fn string_end(b: &[u8], start: usize, depth: usize) -> Result<usize, Diagnostic> {
    if depth > 256 {
        return Err(Diagnostic::lexical(
            start,
            "src.nesting-limit",
            "template nesting exceeds 256 levels",
        ));
    }
    let mut i = start + 1;
    let mut braces = 0;
    while i < b.len() {
        match b[i] {
            b'\r' | b'\n' => break,
            b'\\' if braces == 0 && !matches!(b.get(i + 1), Some(b'\r' | b'\n')) => i += 2,
            b'"' if braces == 0 => return Ok(i + 1),
            b'"' => i = string_end(b, i, depth + 1)?,
            b'$' if braces == 0 && b.get(i + 1) == Some(&b'{') => {
                braces = 1;
                i += 2
            }
            b'{' if braces > 0 => {
                braces += 1;
                i += 1
            }
            b'}' if braces > 0 => {
                braces -= 1;
                i += 1
            }
            _ => i += 1,
        }
    }
    Err(Diagnostic::lexical(
        start,
        "text.template",
        "unterminated string or interpolation",
    ))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn preserves_token_boundaries_and_offsets() {
        let mut lexer = Lexer::new("\r\nreturn7 -> 255");
        for (kind, text, start) in [
            (Kind::Word, "return7", 2),
            (Kind::Symbol, "->", 10),
            (Kind::Integer, "255", 13),
            (Kind::End, "", 16),
        ] {
            let token = lexer.next().unwrap();
            assert_eq!((token.kind, token.text, token.start), (kind, text, start));
        }
    }

    #[test]
    fn postfix_dereference_is_one_token() {
        for (source, tokens) in [
            ("p.*=v", "p .* = v"),
            ("p.*==v", "p .* == v"),
            ("p.* * 2", "p .* * 2"),
            ("pp.*.*.x", "pp .* .* . x"),
            ("io.*#run()", "io .* # run ( )"),
            ("p. *", "p . *"),
        ] {
            let mut lexer = Lexer::new(source);
            for expected in tokens.split_whitespace() {
                let token = lexer.next().unwrap();
                assert_eq!(token.text, expected, "{source} at byte {}", token.start);
            }
            assert_eq!(lexer.next().unwrap().kind, Kind::End, "{source}");
        }
    }

    #[test]
    fn dereference_ends_a_line_but_multiplication_continues_it() {
        let mut lexer = Lexer::new("p.*\n[1]\n2 *\np.*");
        for expected in ["p", ".*", "\n", "[", "1", "]", "\n", "2", "*", "p", ".*"] {
            assert_eq!(lexer.next().unwrap().text, expected);
        }
        assert_eq!(lexer.next().unwrap().kind, Kind::End);
    }

    #[test]
    fn invalid_characters_report_the_first_byte() {
        let mut lexer = Lexer::new("  鈴7");
        let error = lexer.next().unwrap_err();
        assert_eq!((error.code, error.offset), ("syntax.grammar", 2));
        assert_eq!(lexer.next().unwrap().text, "7");
    }
}
