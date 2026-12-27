#include "BookSystem.hpp"
#include <sstream>

int bookSystem::findBook(const std::string &ISBN) {
    std::vector<int> v = ISBNIndex.find(ISBN);
    if (v.empty()) {
        return -1;
    }
    return v[0];
}

std::vector<std::string> bookSystem::splitKeywords(const std::string &keywords) {
    std::vector<std::string> v;
    std::stringstream str(keywords);
    std::string keyword;
    while (std::getline(str, keyword, '|')) {
        v.push_back(keyword);
    }
    return v;
}

void bookSystem::printBook(book b) {
    std::cout << b.ISBN << '\t' << b.name << '\t'
              << b.author << '\t' << b.keyword << '\t';
    long long integer = b.price / 100;
    long long decimal = b.price % 100;
    std::cout << integer << '.';
    if (decimal < 10) {
        std::cout << 0 << decimal;
    } else {
        std::cout << decimal;
    }
    std::cout << '\t' << b.stock << '\n';
}

long long bookSystem::parseMoney(std::string money) {
    auto pos = money.find('.');
    if (pos == std::string::npos) {
        std::stringstream str(money);
        long long temp;
        str >> temp;
        return temp * 100;
    }
    std::string string1;
    std::string string2;
    string1 = money.substr(0, pos);
    string2 = money.substr(pos + 1);
    std::stringstream str1(string1);
    std::stringstream str2(string2);
    long long longlong1;
    long long longlong2;
    str1 >> longlong1;
    str2 >> longlong2;
    if (string2.size() == 1) {
        return longlong1 * 100 + longlong2 * 10;
    } else {
        return longlong1 * 100 + longlong2;
    }
}

std::string bookSystem::getISBN(int offset) {
    if (offset == -1) {
        return {};
    }
    book temp;
    bookFile.read(temp, offset);
    return temp.ISBN;
}

int bookSystem::selectBook(const std::string &ISBN) {
    int offset = findBook(ISBN);
    if (offset != -1) {
        return offset;
    }
    book temp;
    std::strcpy(temp.ISBN, ISBN.c_str());
    offset = bookFile.write(temp);
    ISBNIndex.insert(ISBN, offset);
    return offset;
}

bool bookSystem::modify(int offset, const std::map<optionType, std::string> &options) {
    if (offset == -1) {
        return false;
    }
    book oldBook;
    bookFile.read(oldBook, offset);
    book newBook = oldBook;
    for (auto i = options.begin(); i != options.end(); ++i) {
        switch (i->first) {
        case optionType::ISBN:
            if (findBook(i->second) != -1) {
                return false;
            }
            std::strcpy(newBook.ISBN, i->second.c_str());
            break;
        case optionType::author:
            std::strcpy(newBook.author, i->second.c_str());
            break;
        case optionType::name:
            std::strcpy(newBook.name, i->second.c_str());
            break;
        case optionType::price:
            newBook.price = parseMoney(i->second);
            break;
        case optionType::keyword:
            std::strcpy(newBook.keyword, i->second.c_str());
            break;
        default:
            return false;
        }
    }
    if (std::strcmp(newBook.ISBN, oldBook.ISBN) != 0) {
        ISBNIndex.del(oldBook.ISBN, offset);
        ISBNIndex.insert(newBook.ISBN, offset);
    }
    if (std::strcmp(newBook.name, oldBook.name) != 0) {
        nameIndex.del(oldBook.name, offset);
        nameIndex.insert(newBook.name, offset);
    }
    if (std::strcmp(newBook.author, oldBook.author) != 0) {
        authorIndex.del(oldBook.author, offset);
        authorIndex.insert(newBook.author, offset);
    }
    if (std::strcmp(newBook.keyword, oldBook.keyword) != 0) {
        std::vector<std::string> oldKeywords = splitKeywords(oldBook.keyword);
        std::vector<std::string> newKeywords = splitKeywords(newBook.keyword);
        for (auto &i : oldKeywords) {
            keywordIndex.del(i, offset);
        }
        for (auto &i : newKeywords) {
            keywordIndex.insert(i, offset);
        }
    }
    bookFile.update(newBook, offset);
    return true;
}

void bookSystem::show(const std::map<optionType, std::string> &options) {
    std::vector<int> offsets;
    if (options.empty()) {
        offsets = ISBNIndex.showAll();
        if (offsets.empty()) {
            std::cout << '\n';
            return;
        }
        for (auto &i : offsets) {
            book temp;
            bookFile.read(temp, i);
            printBook(temp);
        }
        return;
    } else {
        auto it = options.begin();
        switch (it->first) {
        case optionType::ISBN:
            offsets = ISBNIndex.find(it->second);
            break;
        case optionType::name:
            offsets = nameIndex.find(it->second);
            break;
        case optionType::author:
            offsets = authorIndex.find(it->second);
            break;
        case optionType::keyword:
            offsets = keywordIndex.find(it->second);
            break;
        }
    }
    if (offsets.empty()) {
        std::cout << '\n';
        return;
    }
    std::vector<std::pair<std::string, int>> result;
    for (int i : offsets) {
        book temp;
        bookFile.read(temp, i);
        result.push_back({temp.ISBN, i});
    }
    std::sort(result.begin(), result.end());
    for (auto &i : result) {
        book temp;
        bookFile.read(temp, i.second);
        printBook(temp);
    }
}

bool bookSystem::buy(std::string ISBN, int quantity, long long &money) {
    int offset = findBook(ISBN);
    if (offset == -1) {
        return false;
    }
    book temp;
    bookFile.read(temp, offset);
    if (temp.stock < quantity) {
        return false;
    }
    temp.stock -= quantity;
    money = quantity * temp.price;
    bookFile.update(temp, offset);
    return true;
}

bool bookSystem::importBooks(int offset, int quantity) {
    if (offset == -1) {
        return false;
    }
    book temp;
    bookFile.read(temp, offset);
    temp.stock += quantity;
    bookFile.update(temp, offset);
    return true;
}
