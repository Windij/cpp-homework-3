// filter_priority k оставляет заявки с приоритетом не ниже k
// порог сохраняется в захвате лямбды

#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Request {
  int id;
  int course;
  int priority;
};

class IsCourse {
 public:
  explicit IsCourse(int course) : course_(course) {}

  bool operator()(const Request& request) const {
    return request.course == course_;
  }

 private:
  int course_;
};

void keepRequests(std::vector<Request>& requests,
                  const std::function<bool(const Request&)>& keep) {
  auto end = std::remove_if(
      requests.begin(), requests.end(),
      [&keep](const Request& request) { return !keep(request); });
  requests.erase(end, requests.end());
}

void printRequests(const std::vector<Request>& requests) {
  if (requests.empty()) {
    std::cout << "(empty)\n";
    return;
  }
  bool first = true;
  for (const Request& request : requests) {
    if (!first) {
      std::cout << ' ';
    }
    std::cout << request.id << ':' << request.course << ':' << request.priority;
    first = false;
  }
  std::cout << '\n';
}

int main() {
  std::vector<Request> requests;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command, extra;
    if (!(input >> command)) {
      continue;
    }

    Request request;
    int value;
    if ((command == "add" &&
         !(input >> request.id >> request.course >> request.priority)) ||
        ((command == "filter_course" || command == "filter_priority") &&
         !(input >> value)) ||
        input >> extra) {
      std::cout << "error\n";
      continue;
    }

    if (command == "quit") {
      break;
    } else if (command == "add") {
      requests.push_back(request);
    } else if (command == "print") {
      printRequests(requests);
    } else if (command == "filter_course") {
      keepRequests(requests, IsCourse(value));
    } else if (command == "filter_priority") {
      keepRequests(requests,
                   [value](const Request& r) { return r.priority >= value; });
    } else if (command == "sort_priority") {
      std::stable_sort(requests.begin(), requests.end(),
                       [](const Request& a, const Request& b) {
                         return a.priority > b.priority;
                       });
    } else {
      std::cout << "error\n";
    }
  }
}
