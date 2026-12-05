// best выводит первую запись с максимальным баллом,для пустого журнала - ошибка

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class LabError : public std::runtime_error {
 public:
  using std::runtime_error::runtime_error;
};

class ParseError : public LabError {
 public:
  using LabError::LabError;
};

class RangeError : public LabError {
 public:
  using LabError::LabError;
};

class StateError : public LabError {
 public:
  using LabError::LabError;
};

struct Entry {
  int id;
  int score;
};

void addEntry(std::vector<Entry>& journal, int id, int score) {
  if (score < 0 || score > 10) {
    throw RangeError("score out of range");
  }
  journal.push_back({id, score});
}

void undoEntry(std::vector<Entry>& journal) {
  if (journal.empty()) {
    throw StateError("nothing to undo");
  }
  journal.pop_back();
}

void printJournal(const std::vector<Entry>& journal) {
  if (journal.empty()) {
    std::cout << "(empty)\n";
    return;
  }
  bool first = true;
  for (const Entry& entry : journal) {
    if (!first) {
      std::cout << ' ';
    }
    std::cout << entry.id << ':' << entry.score;
    first = false;
  }
  std::cout << '\n';
}

void printBest(const std::vector<Entry>& journal) {
  if (journal.empty()) {
    throw StateError("journal is empty");
  }
  Entry best = journal.front();
  for (const Entry& entry : journal) {
    if (entry.score > best.score) {
      best = entry;
    }
  }
  std::cout << best.id << ':' << best.score << '\n';
}

int main() {
  std::vector<Entry> journal;
  std::string line;
  while (std::getline(std::cin, line)) {
    try {
      std::istringstream input(line);
      std::string command;
      if (!(input >> command)) {
        continue;
      }

      int id = 0;
      int score = 0;
      if (command == "add" && !(input >> id >> score)) {
        throw ParseError("expected: add id score");
      }
      std::string extra;
      if (input >> extra) {
        throw ParseError("too many arguments");
      }

      if (command == "stop") {
        break;
      } else if (command == "add") {
        addEntry(journal, id, score);
      } else if (command == "undo") {
        undoEntry(journal);
      } else if (command == "list") {
        printJournal(journal);
      } else if (command == "best") {
        printBest(journal);
      } else {
        throw ParseError("unknown command");
      }
    } catch (const LabError& error) {
      std::cout << "error: " << error.what() << '\n';
    }
  }
}
