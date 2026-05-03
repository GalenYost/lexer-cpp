#include <lexer.h>
#include <fstream>

char Lexer::peek() {
    if (pos >= src.length()) {
        return '\0';
    }
    return src[pos];
}

char Lexer::advance() {
    if (pos >= src.length()) {
        return '\0';
    }

    char c = src[pos++];

    if (c == '\n') {
        line++;
        col = 1;
    } else {
        col++;
    }

    return c;
}

Lexer::Lexer(const std::filesystem::path &path) {
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("could not open file");
    }
    std::stringstream ss;
    ss << file.rdbuf();
    src_buf = ss.str();
    src = src_buf;
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;

    while (pos < src.length()) {
        char c = peek();

        if (std::isspace(c)) {
            advance();
            continue;
        }

        size_t start_pos = pos;
        size_t start_line = line;
        size_t start_col = col;

        if (c == '#') {
            while (peek() != '\n' && peek() != '\0') {
                advance();
            }
            tokens.push_back(Token {
                .type = TokenType::PREPROC,
                .value = src.substr(start_pos, pos - start_pos),
                .line = start_line,
                .col = start_col
            });
            continue;
        }

        if (c == '!') {
            while (peek() != '\n' && peek() != '\0') {
                advance();
            }
            tokens.push_back(Token {
                .type = TokenType::COMMENT,
                .value = src.substr(start_pos, pos - start_pos),
                .line = start_line,
                .col = start_col
            });
            continue;
        }

        if (c == '"' || c == '\'') {
            char quote = c;
            size_t content_length = 0;
            advance();

            while (peek() != '\0') {
                if (peek() == quote) {
                    if (src[pos + 1] == quote) {
                        advance();
                        advance();
                        content_length++;
                        continue;
                    } else {
                        advance();
                        break;
                    }
                }
                advance();
                content_length++;
            }

            TokenType type = (content_length == 1) ? TokenType::CHAR : TokenType::STRING;

            tokens.push_back(Token {
                .type = type,
                .value = src.substr(start_pos, pos - start_pos),
                .line = start_line,
                .col = start_col
            });
            continue;
        }

        if ((c == 'Z' || c == 'z') && (peek() == '\'' || peek() == '"')) {
            advance(); 
            char quote = peek();
            advance(); 
            while (std::isxdigit(peek())) {
                advance();
            }
            if (peek() == quote) advance();
            tokens.push_back(Token {
                .type = TokenType::HEX,
                .value = src.substr(start_pos, pos - start_pos),
                .line = start_line,
                .col = start_col
            });
            continue;
        }

        if (std::isdigit(c)) {
            bool is_float = false;
            while (std::isdigit(peek()) || peek() == '.') {
                if (peek() == '.') {
                    if (is_float) break;
                    is_float = true;
                }
                advance();
            }

            TokenType type = is_float ? TokenType::FLOAT : TokenType::INT;
            tokens.push_back(Token {
                .type = type,
                .value = src.substr(start_pos, pos - start_pos),
                .line = start_line,
                .col = start_col
            });
            continue;
        }

        if (c == '.' && std::isalpha(peek())) {
            advance(); 
            while (std::isalpha(peek())) {
                advance();
            }
            if (peek() == '.') advance(); 
            
            tokens.push_back(Token {
                .type = TokenType::OPERATOR,
                .value = src.substr(start_pos, pos - start_pos),
                .line = start_line,
                .col = start_col
            });
            continue;
        }

        if (std::isalpha(c) || c == '_') {
            while (std::isalnum(peek()) || peek() == '_') {
                advance();
            }

            std::string_view lexeme = src.substr(start_pos, pos - start_pos);
            
            std::string lower_lexeme;
            for (char ch : lexeme) lower_lexeme += std::tolower(ch);

            TokenType type = TokenType::IDENTIFIER;

            if (lower_lexeme == "if" || lower_lexeme == "else" || lower_lexeme == "do" || 
                lower_lexeme == "while" || lower_lexeme == "return" || lower_lexeme == "select" || 
                lower_lexeme == "case" || lower_lexeme == "stop" || lower_lexeme == "then") {
                type = TokenType::STATEMENT;
            } else if (lower_lexeme == "program" || lower_lexeme == "end" || lower_lexeme == "integer" || 
                       lower_lexeme == "real" || lower_lexeme == "complex" || lower_lexeme == "character" || 
                       lower_lexeme == "logical" || lower_lexeme == "print" || lower_lexeme == "implicit" || 
                       lower_lexeme == "none" || lower_lexeme == "call" || lower_lexeme == "subroutine" || 
                       lower_lexeme == "function") {
                type = TokenType::KEYWORD;
            }

            tokens.push_back(Token {
                .type = type,
                .value = lexeme,
                .line = start_line,
                .col = start_col
            });
            continue;
        }

        if (std::string_view("+-*%=<>/&").find(c) != std::string_view::npos || c == ':') {
            advance();
            char next = peek();
            if ((c == '=' && next == '=') || (c == '/' && next == '=') ||
                (c == '<' && next == '=') || (c == '>' && next == '=') ||
                (c == '=' && next == '>') || (c == '*' && next == '*') ||
                (c == '/' && next == '/') || (c == ':' && next == ':')) {
                advance();
            }
            tokens.push_back(Token {
                .type = TokenType::OPERATOR,
                .value = src.substr(start_pos, pos - start_pos),
                .line = start_line,
                .col = start_col
            });
            continue;
        }

        if (std::string_view("()[]%,").find(c) != std::string_view::npos) {
            advance();
            tokens.push_back(Token {
                .type = TokenType::PUNCT,
                .value = src.substr(start_pos, 1),
                .line = start_line,
                .col = start_col
            });
            continue;
        }

        advance();
        tokens.push_back(Token {
            .type = TokenType::UNKNOWN,
            .value = src.substr(start_pos, 1),
            .line = start_line,
            .col = start_col
        });
    }

    tokens.push_back(Token {
        .type = TokenType::END_OF_FILE,
        .value = "",
        .line = line,
        .col = col
    });
    return tokens;
}
