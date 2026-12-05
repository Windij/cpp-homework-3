// Copy-and-swap: копируем в temp и обмениваем его буфер с текущим.
// Move-and-swap: забираем буфер в temp и затем обмениваем поля
// move a a сохраняет текст. При обычном move источник становится пустым

#include <cstddef>
#include <cstring>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

class Draft {
 public:
  Draft() = default;
  ~Draft() { delete[] data_; }

  Draft(const Draft& other) {
    if (other.size_ != 0) {
      data_ = new char[other.size_ + 1];
      std::memcpy(data_, other.data_, other.size_ + 1);
      size_ = other.size_;
      capacity_ = other.size_;
    }
  }

  Draft& operator=(const Draft& other) {
    Draft temp(other);
    swap(temp);
    return *this;
  }

  Draft(Draft&& other) noexcept { swap(other); }

  Draft& operator=(Draft&& other) noexcept {
    if (this != &other) {
      Draft temp(std::move(other));
      swap(temp);
    }
    return *this;
  }

  void append(const std::string& text) {
    if (text.empty()) {
      return;
    }
    const std::size_t maxCapacity = std::numeric_limits<std::size_t>::max() - 1;
    if (text.size() > maxCapacity - size_) {
      throw std::length_error("draft is too long");
    }
    std::size_t newSize = size_ + text.size();
    if (newSize > capacity_) {
      std::size_t newCapacity = newSize;
      if (capacity_ <= maxCapacity / 2 && capacity_ * 2 > newSize) {
        newCapacity = capacity_ * 2;
      }
      char* buffer = new char[newCapacity + 1];
      if (size_ > 0) {
        std::memcpy(buffer, data_, size_);
      }
      delete[] data_;
      data_ = buffer;
      capacity_ = newCapacity;
    }
    std::memcpy(data_ + size_, text.data(), text.size());
    size_ = newSize;
    data_[size_] = '\0';
  }

  void clear() {
    delete[] data_;
    data_ = nullptr;
    size_ = 0;
    capacity_ = 0;
  }

  friend std::ostream& operator<<(std::ostream& out, const Draft& draft) {
    if (draft.size_ == 0) {
      return out << "(empty)";
    }
    return out.write(draft.data_, (std::streamsize)draft.size_);
  }

 private:
  void swap(Draft& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  char* data_ = nullptr;
  std::size_t size_ = 0;
  std::size_t capacity_ = 0;
};

int main() {
  std::map<std::string, Draft> drafts;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command, name, argument, extra;
    if (!(input >> command)) {
      continue;
    }
    if (command == "quit" && !(input >> extra)) {
      break;
    }

    bool needsArgument =
        command == "append" || command == "copy" || command == "move";
    if (!(input >> name) || (needsArgument && !(input >> argument)) ||
        input >> extra) {
      std::cout << "error\n";
      continue;
    }

    if (command == "new") {
      drafts[name].clear();
      continue;
    }
    auto target = drafts.find(name);
    if (target == drafts.end()) {
      std::cout << "error\n";
      continue;
    }
    if (command == "append") {
      target->second.append(argument);
    } else if (command == "show") {
      std::cout << target->second << '\n';
    } else if (command == "copy" || command == "move") {
      auto source = drafts.find(argument);
      if (source == drafts.end()) {
        std::cout << "error\n";
      } else if (command == "copy") {
        target->second = source->second;
      } else {
        target->second = std::move(source->second);
      }
    } else {
      std::cout << "error\n";
    }
  }
}
