#include <iostream>
#include <string>
#include <vector>
#include <memory>

enum class BookType {
    FICTION,
    TECHNICAL
};

class Book {
private:
    std::string author;
    std::string title;
    BookType type;

public:
    Book(const std::string& author, const std::string& title, BookType type)
        : author(author), title(title), type(type) {
        if (author.empty() || title.empty()) {
            throw std::invalid_argument("Автор и название книги не могут быть пустыми");
        }
    }

    const std::string& getAuthor() const { return author; }
    const std::string& getTitle() const { return title; }
    BookType getType() const { return type; }

    virtual ~Book() = default;
};

class Library {
private:
    std::vector<std::unique_ptr<Book>> books;

public:
    void addBook(std::unique_ptr<Book> book) {
        books.push_back(std::move(book));
    }

    void countBooksByTypeWithSwitch() const {
        int fictionCount = 0;
        int technicalCount = 0;

        for (const auto& book : books) {
            switch (book->getType()) {
            case BookType::FICTION:
                fictionCount++;
                break;
            case BookType::TECHNICAL:
                technicalCount++;
                break;
            }
        }

        std::cout << "Количество книг по типам (со switch):" << std::endl;
        std::cout << "Художественная литература: " << fictionCount << std::endl;
        std::cout << "Техническая литература: " << technicalCount << std::endl;
        std::cout << "Всего книг: " << books.size() << std::endl << std::endl;
    }

    void countBooksByTypeWithoutSwitch() const {
        int fictionCount = 0;
        int technicalCount = 0;

        for (const auto& book : books) {
            if (book->getType() == BookType::FICTION) {
                fictionCount++;
            }
            else if (book->getType() == BookType::TECHNICAL) {
                technicalCount++;
            }
        }

        std::cout << "Количество книг по типам (без switch):" << std::endl;
        std::cout << "Художественная литература: " << fictionCount << std::endl;
        std::cout << "Техническая литература: " << technicalCount << std::endl;
        std::cout << "Всего книг: " << books.size() << std::endl << std::endl;
    }

    void printAllBooks() const {
        std::cout << "Все книги в библиотеке:" << std::endl;
        for (size_t i = 0; i < books.size(); i++) {
            const auto& book = books[i];
            std::string typeStr = (book->getType() == BookType::FICTION) ?
                "Художественная" : "Техническая";
            std::cout << i + 1 << ". \"" << book->getTitle() << "\" - "
                << book->getAuthor() << " (" << typeStr << ")" << std::endl;
        }
        std::cout << std::endl;
    }

    ~Library() = default;
};

int main() {
    try {
        Library library;

        library.addBook(std::make_unique<Book>("Лев Толстой", "Война и мир", BookType::FICTION));
        library.addBook(std::make_unique<Book>("Николай Гоголь", "Ревизор", BookType::FICTION));
        library.addBook(std::make_unique<Book>("Роберт Мартин", "Чистый код", BookType::TECHNICAL));
        library.addBook(std::make_unique<Book>("Александр Пушкин", "Онегин", BookType::FICTION));

        library.printAllBooks();

        library.countBooksByTypeWithSwitch();

        library.countBooksByTypeWithoutSwitch();

    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
