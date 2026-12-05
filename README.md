# Контрольная работа №3 по C++

Пять отдельных программ на C++20. Для сборки нужен CMake 3.20 или новее.

```bash
cmake -S . -B build
cmake --build build
```

Чтобы собрать и запустить только журнал:

```bash
cmake --build build --target lab_journal
./build/lab_journal
```

| Программа | Файл | Тема |
|---|---|---|
| `lab_journal` | [01-lab-journal/main.cpp](01-lab-journal/main.cpp) | Исключения для ввода, баллов и состояния журнала |
| `universal_pair` | [02-universal-pair/main.cpp](02-universal-pair/main.cpp) | Шаблон `Pair`, `concept` и перегрузка операторов |
| `draft` | [03-draft/main.cpp](03-draft/main.cpp) | Копирование и перемещение буфера |
| `request_filter` | [04-request-filter/main.cpp](04-request-filter/main.cpp) | Функтор, лямбды и `std::function` |
| `resource_guard` | [05-resource-guard/main.cpp](05-resource-guard/main.cpp) | RAII и освобождение ресурса при исключении |

Каждая программа запускается из `build/`. Первые четыре читают по одной команде на строку. `resource_guard` запускает сценарии сам.

## Дополнения

- В журнале команда `best` печатает запись с наибольшим баллом. Для одинаковых баллов выбирает первую запись.
- В паре команда `swap_parts room i` или `swap_parts course i` печатает пару по индексу `i` с полями в обратном порядке. Запись в журнале сохраняется.
- Фильтр `filter_priority k` оставляет заявки с приоритетом от `k` включительно.
- У стража `rename()` переименовывает захваченный принтер. В сценарии видно новое имя при использовании и освобождении.

## Пример команды best

Ввод:

```text
add 1 8
add 2 10
add 3 10
best
stop
```

Вывод:

```text
2:10
```

В черновике `copy a a` и `move a a` сохраняют текст. При перемещении между разными черновиками источник становится пустым, и в него можно снова дописывать.

ИИ помог подготовить README.md и сделать ревью.
