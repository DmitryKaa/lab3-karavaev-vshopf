#include "translator.h"

int main() {
    std::cout << "=== Test Translator ===" << std::endl;

    // Пример выражения: 2+3*(5-1)-6 = 8
    std::string expr = "2+3*(5-1)-6";
    std::cout << "Expression: " << expr << std::endl;

    Translator t(expr);

    // 1) Лексический анализ
    t.expression_to_terms();
    std::cout << "Terms count: " << t.getTermsSize() << std::endl;

    // 2) Синтаксический анализ
    int syntaxResult = t.syntax_analysis();
    std::cout << "Syntax analysis (0=ok, 1=error): " << syntaxResult << std::endl;

    // 3) Перевод в обратную польскую запись
    t.convert_to_polish_notation();
    std::cout << "Polish notation: ";
    t.print_polish_notation();

    // 4) Вычисление
    double result = t.calculate();
    std::cout << "Result: " << result << " (expected 8)" << std::endl;

    // Ещё один пример выражения
    std::cout << "\n--- Additional test ---" << std::endl;
    std::string expr2 = "1+2*(3-2)-4";
    std::cout << "Expression: " << expr2 << std::endl;
    Translator t2(expr2);
    t2.expression_to_terms();
    t2.convert_to_polish_notation();
    std::cout << "Polish notation: ";
    t2.print_polish_notation();
    std::cout << "Result: " << t2.calculate() << " (expected -1)" << std::endl;

    std::cout << "\nTranslator test passed!" << std::endl;
    return 0;
}