#pragma once

#include <string>
#include <vector>
#include <filesystem>

enum class TokenType {
    INT, FLOAT, HEX,
    STRING, CHAR,
    PREPROC,
    COMMENT,
    KEYWORD,
    STATEMENT,
    OPERATOR,
    PUNCT,
    IDENTIFIER,
    UNKNOWN, END_OF_FILE,
};

struct Token {
    TokenType type;
    std::string_view value;
    size_t line;
    size_t col;

    std::string type_str() {
        switch (type) {
            case TokenType::INT: return "INT";
            case TokenType::FLOAT: return "FLOAT";
            case TokenType::HEX: return "HEX";
            case TokenType::STRING: return "STRING";
            case TokenType::CHAR: return "CHAR";
            case TokenType::PREPROC: return "PREPROC";
            case TokenType::COMMENT: return "COMMENT";
            case TokenType::KEYWORD: return "KEYWORD";
            case TokenType::STATEMENT: return "STATEMENT";
            case TokenType::OPERATOR: return "OPERATOR";
            case TokenType::PUNCT: return "PUNCT";
            case TokenType::IDENTIFIER: return "IDENTIFIER";
            case TokenType::UNKNOWN: return "UNKNOWN";
            case TokenType::END_OF_FILE: return "EOF";
        }
    };
};

class Lexer {
    private:
        std::string src_buf;
        std::string_view src;
        size_t pos = 0;
        size_t line = 0;
        size_t col = 1;

        std::vector<Token> content;

        [[nodiscard]] char peek();
        char advance();

    public:
        explicit Lexer(const std::filesystem::path &path);
        std::vector<Token> tokenize();
};
