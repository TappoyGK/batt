use crate::Diagnostic;

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Kind {
    Word,
    Integer,
    String,
    Symbol,
    End,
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
}

impl<'a> Lexer<'a> {
    pub fn new(source: &'a str) -> Self {
        Self { source, pos: 0 }
    }

    pub fn next(&mut self) -> Result<Token<'a>, Diagnostic> {
        let bytes = self.source.as_bytes();
        while bytes.get(self.pos).is_some_and(u8::is_ascii_whitespace) {
            self.pos += 1;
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
                loop {
                    match bytes.get(self.pos) {
                        Some(b'"') => {
                            self.pos += 1;
                            break;
                        }
                        Some(b'\n') | None => {
                            return Err(Diagnostic::new(
                                start,
                                "lex.string",
                                "文字列を閉じてください",
                            ));
                        }
                        Some(b'\\') if self.pos + 1 < bytes.len() => self.pos += 2,
                        _ => self.pos += 1,
                    }
                }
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
                while bytes.get(self.pos).is_some_and(u8::is_ascii_digit) {
                    self.pos += 1;
                }
                if bytes
                    .get(self.pos)
                    .is_some_and(|b| b.is_ascii_alphabetic() || *b == b'_')
                {
                    return Err(Diagnostic::new(
                        self.pos,
                        "lex.number",
                        "整数の直後に名前は書けません",
                    ));
                }
                Kind::Integer
            }
            b'(' | b')' | b'{' | b'}' | b'[' | b']' | b',' | b':' | b'+' | b'-' | b'*' | b'/'
            | b'%' | b'&' | b'|' | b'^' | b'!' | b'~' | b'<' | b'>' | b'=' | b'.' => {
                if matches!(
                    bytes.get(start..start + 2),
                    Some(
                        b"->"
                            | b"=="
                            | b"!="
                            | b"<="
                            | b">="
                            | b"&&"
                            | b"||"
                            | b".."
                            | b"<<"
                            | b">>"
                            | b"=>"
                    )
                ) {
                    self.pos += 1;
                }
                Kind::Symbol
            }
            _ => {
                let ch = self.source[start..].chars().next().unwrap();
                self.pos = start + ch.len_utf8();
                return Err(Diagnostic::new(
                    start,
                    "lex.character",
                    format!("ここでは {ch:?} を使えません"),
                ));
            }
        };
        Ok(Token {
            kind,
            text: &self.source[start..self.pos],
            start,
        })
    }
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
    fn invalid_characters_report_the_first_byte() {
        let mut lexer = Lexer::new("  鈴7");
        let error = lexer.next().unwrap_err();
        assert_eq!((error.code, error.offset), ("lex.character", 2));
        assert_eq!(lexer.next().unwrap().text, "7");
    }
}
