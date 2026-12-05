// PairValue требует, чтобы значения можно было печатать и сравнивать через ==
// Pair<std::vector<int>, int> не подойдёт: для vector нет потокового operator<<
// swap_parts возвращает новую пару с полями в обратном порядке

#include <concepts>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

template <typename T>
concept PairValue = requires(std::ostream& out, const T& a, const T& b) {
  { out << a } -> std::same_as<std::ostream&>;
  { a == b } -> std::convertible_to<bool>;
};

template <PairValue First, PairValue Second>
struct Pair {
  First first;
  Second second;

  Pair(const First& firstValue, const Second& secondValue)
      : first(firstValue), second(secondValue) {}

  bool operator==(const Pair& other) const {
    return bool(first == other.first) && bool(second == other.second);
  }

  friend std::ostream& operator<<(std::ostream& out, const Pair& pair) {
    return out << '(' << pair.first << ", " << pair.second << ')';
  }

  Pair<Second, First> swap_parts() const {
    return Pair<Second, First>(second, first);
  }
};

template <typename T>
bool hasIndex(const std::vector<T>& pairs, int index) {
  return index >= 0 && (std::size_t)index < pairs.size();
}

template <typename First, typename Second>
bool runJournal(const std::string& command, std::istringstream& input,
                std::vector<Pair<First, Second>>& pairs) {
  std::string extra;
  if (command == "put") {
    First first;
    Second second;
    if (!(input >> first >> second) || input >> extra) {
      return false;
    }
    pairs.emplace_back(first, second);
  } else if (command == "print") {
    if (input >> extra) {
      return false;
    }
    for (std::size_t i = 0; i < pairs.size(); ++i) {
      if (i > 0) {
        std::cout << ' ';
      }
      std::cout << pairs[i];
    }
    std::cout << '\n';
  } else if (command == "eq") {
    int i, j;
    if (!(input >> i >> j) || input >> extra || !hasIndex(pairs, i) ||
        !hasIndex(pairs, j)) {
      return false;
    }
    std::cout << (pairs[i] == pairs[j] ? "equal" : "not equal") << '\n';
  } else if (command == "swap_parts") {
    int i;
    if (!(input >> i) || input >> extra || !hasIndex(pairs, i)) {
      return false;
    }
    std::cout << pairs[i].swap_parts() << '\n';
  } else {
    return false;
  }
  return true;
}

bool findRoom(std::istringstream& input,
              const std::vector<Pair<std::string, int>>& rooms) {
  std::string name, extra;
  if (!(input >> name) || input >> extra) {
    return false;
  }
  for (const auto& pair : rooms) {
    if (pair.first == name) {
      std::cout << pair << '\n';
      return true;
    }
  }
  return false;
}

int main() {
  std::vector<Pair<std::string, int>> rooms;
  std::vector<Pair<int, std::string>> courses;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command, journal;
    if (!(input >> command)) {
      continue;
    }
    if (!(input >> journal)) {
      if (command == "quit") {
        break;
      }
      std::cout << "error\n";
      continue;
    }

    bool ok = false;
    if (journal == "room") {
      if (command == "find") {
        ok = findRoom(input, rooms);
      } else {
        ok = runJournal(command, input, rooms);
      }
    } else if (journal == "course") {
      ok = runJournal(command, input, courses);
    }
    if (!ok) {
      std::cout << "error\n";
    }
  }
}
