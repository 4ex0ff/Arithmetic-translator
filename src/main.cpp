#include <iostream>
#include <string>

#include "Translator.hpp"
#include "Errors.hpp"

int main() {
	std::cout << "Arithmetic Expression Translator" << std::endl;
	std::cout << "Enter an expression (or 'exit' to exit):" << std::endl;

	std::string line;
	while (std::getline(std::cin, line)) {
		if (line == "exit") {
			break;
		}

		Translator translator;
		try {
			double result = translator.translate(line);
			std::cout << "= " << result << std::endl;
		}
		catch (const LexicalError& e) {
			std::cerr << "Lexical error: " << e.what() << std::endl;
		}
		catch (const SyntaxError& e) {
			std::cerr << "Syntax error: " << e.what() << std::endl;
		}
		catch (const EvaluationError& e) {
			std::cerr << "Evaluation error: " << e.what() << std::endl;
		}
		catch (const std::exception& e) {
			std::cerr << "Error: " << e.what() << std::endl;
		}

		std::cout << std::endl << "Enter an expression (or 'exit' to exit):" << std::endl;
	}

	return 0;
}
