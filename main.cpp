#include <lexer.h>
#include <iostream>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <source_file.f90>\n";
        return 1;
    }

    try {
        Lexer lexer(argv[1]); 
        std::vector<Token> tokens = lexer.tokenize();

        std::cout << std::left 
                  << std::setw(18) << "TOKEN CLASS" 
                  << std::setw(25) << "LEXEME" 
                  << std::setw(10) << "LINE:COL" << "\n";
        std::cout << std::string(55, '-') << "\n";

        for (auto& t : tokens) {
            if (t.type == TokenType::END_OF_FILE) break;
            
            std::string pos = std::to_string(t.line) + ":" + std::to_string(t.col);
            
            std::cout << std::left 
                      << std::setw(18) << t.type_str() 
                      << std::setw(25) << t.value 
                      << std::setw(10) << pos << "\n";
        }

    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
