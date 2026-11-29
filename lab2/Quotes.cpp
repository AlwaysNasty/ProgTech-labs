#include "Quotes.h"

#include <fstream>
#include <ostream>
#include <sstream>
#include <string_view>

#include "LabException.h"

namespace {

struct QuoteMarks {
    std::string_view opening;
    std::string_view closing;
};

constexpr QuoteMarks marks[] = {{"«", "»"}, {"\"", "\""}, {"“", "”"}, {"„", "“"}};

bool startsWith(std::string_view text, std::string_view prefix) {
    return text.substr(0, prefix.size()) == prefix;
}

bool endsWith(std::string_view text, std::string_view suffix) {
    return text.size() >= suffix.size() && text.substr(text.size() - suffix.size()) == suffix;
}

std::size_t findClosing(std::string_view text, std::size_t begin, const QuoteMarks& pair) {
    if (pair.opening == pair.closing) return text.find(pair.closing, begin);
    int depth = 1;
    for (std::size_t i = begin; i < text.size();) {
        if (startsWith(text.substr(i), pair.closing)) {
            if (--depth == 0) return i;
            i += pair.closing.size();
        } else if (startsWith(text.substr(i), pair.opening)) {
            ++depth;
            i += pair.opening.size();
        } else {
            ++i;
        }
    }
    return std::string_view::npos;
}

bool isSentence(std::string_view inside, std::string_view after) {
    const auto last = inside.find_last_not_of(" \t\r\n");
    if (last == std::string_view::npos) return false;
    inside = inside.substr(0, last + 1);
    // Точка может стоять снаружи кавычек, а после прямой речи возможны слова автора.
    for (std::string_view end : {".", "!", "?", "…"}) {
        if (endsWith(inside, end) || startsWith(after, end)) return true;
    }
    if (startsWith(after, ",")) {
        const auto next = after.find_first_not_of(" \t", 1);
        if (next != std::string_view::npos) {
            const auto rest = after.substr(next);
            return startsWith(rest, "—") || startsWith(rest, "–") || startsWith(rest, "-");
        }
    }
    return false;
}

}

void printQuotes(std::ostream& out, const std::string& fileName) {
    std::ifstream file(fileName);
    if (!file) throw LabException("Не удалось открыть файл для чтения: " + fileName);

    std::ostringstream buffer;
    std::string line;
    while (std::getline(file, line)) {
        buffer << line << '\n';
    }
    if (file.bad() || !file.eof()) throw LabException("Ошибка чтения файла: " + fileName);

    const std::string text = buffer.str();
    const std::string_view source(text);
    bool found = false;
    for (std::size_t i = 0; i < source.size();) {
        const QuoteMarks* pair = nullptr;
        for (const auto& candidate : marks) {
            if (startsWith(source.substr(i), candidate.opening)) {
                pair = &candidate;
                break;
            }
        }
        if (!pair) {
            ++i;
            continue;
        }

        const auto begin = i + pair->opening.size();
        const auto end = findClosing(source, begin, *pair);
        if (end == std::string_view::npos) {
            i = begin;
            continue;
        }
        const auto next = end + pair->closing.size();
        if (isSentence(source.substr(begin, end - begin), source.substr(next))) {
            out << source.substr(i, next - i) << '\n';
            found = true;
        }
        i = next;
    }
    if (!found) out << "В файле нет предложений в кавычках\n";
}
