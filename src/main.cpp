#include <iostream>

#include <fstream>

#include <string>

#include <optional>

#include "lex/lexer.hpp"

/* class XCFILE translate the source-file into string for lexical analyzer */
/* класс XCFILE преобразует исходник в строку для дальнейшего лекс. анализа */
class XCFILE {
private:
    std::string FNAME;

public:

    /* constructor by default */
    /* конструктор по умолчанию */
    explicit XCFILE(const std::string& name)
        : FNAME(name) {}

    /* function read file and write it in std::string */
    /* функция читает файл и записывает его в строку*/
    std::optional<std::string> FTSTR()
    {
        /* open file */
        /* открываем файл */
        std::ifstream in{FNAME , std::ios::binary};
        if(!in) return std::nullopt;

        /* write source chars into DATA string */
        /* записываем исходные символы в строку DATA */
        std::string DATA{std::istreambuf_iterator<char>{in} , {}};
        if(in.bad()) return std::nullopt;

        return DATA;

    }

};

int main()
{
    /* create a FILE object and get the data */
    /* создаём обьект файла и получаем с него данные */
    std::string fname = "my_test.txt";                      // debug
    XCFILE f{fname};

    /* call the file-method and save src in variable */
    /* вызываем метод класса и сохраняем исходник в переменную */
    const auto SRC = f.FTSTR();
    if(!SRC) {
        std::cerr << "file \"" << fname << "\" not exist\n";
        return 1;
    }

    lex lexer(*SRC);
    std::vector<tk> tkns = lexer.analyzer();

    for (const auto& t : tkns)
    {
        std::cout << static_cast<int>(t.type) << " '" << t.lexeme << "' " << t.line << ':' << t.column << '\n';
    }


    return 0;
}
