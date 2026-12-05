// PrinterGuard захватывает учебный принтер. Метод rename меняет его имя
// при исключении released печатается перед error, а флаг busy сброшен

#include <iostream>
#include <stdexcept>
#include <string>

struct Printer {
  std::string name;
  bool busy = false;
};

class PrinterGuard {
 public:
  explicit PrinterGuard(Printer& printer) : printer_(printer) {
    if (printer_.busy) {
      throw std::runtime_error("printer is busy");
    }
    printer_.busy = true;
    std::cout << "acquired " << printer_.name << '\n';
  }

  ~PrinterGuard() {
    printer_.busy = false;
    std::cout << "released " << printer_.name << '\n';
  }

  PrinterGuard(const PrinterGuard&) = delete;
  PrinterGuard& operator=(const PrinterGuard&) = delete;

  void use() const {
    if (printer_.busy) {
      std::cout << "using " << printer_.name << '\n';
    }
  }

  void rename(const std::string& name) { printer_.name = name; }

 private:
  Printer& printer_;
};

void printState(const Printer& printer) {
  std::cout << (printer.busy ? "busy" : "free") << '\n';
}

int main() {
  Printer printer{"lab-printer"};
  {
    PrinterGuard guard(printer);
    guard.use();
  }
  printState(printer);

  try {
    {
      PrinterGuard guard(printer);
      throw std::runtime_error("simulated failure");
    }
  } catch (const std::exception& error) {
    std::cout << "error: " << error.what() << '\n';
  }
  printState(printer);

  {
    PrinterGuard guard(printer);
    guard.rename("spare-printer");
    guard.use();
  }
  printState(printer);
}
