#include <charconv>
#include <clocale>
#include <iostream>
#include <string>
#include <system_error>

#include "file_tasks.h"

bool ReadInt(const std::string& prompt, int* value) {
  while (true) {
    std::cout << prompt;
    std::string line{};
    if (!std::getline(std::cin, line)) {
      return false;
    }

    int parsed_value{0};
    const char* const begin{line.data()};
    const char* const end{begin + line.size()};
    const std::from_chars_result result{
        std::from_chars(begin, end, parsed_value)};
    if (result.ec == std::errc() && result.ptr == end) {
      *value = parsed_value;
      return true;
    }
    std::cout << "Ошибка: введите одно целое число.\n";
  }
}

bool ReadPositiveInt(const std::string& prompt, int* value) {
  while (true) {
    int parsed_value{0};
    if (!ReadInt(prompt, &parsed_value)) {
      return false;
    }
    if (parsed_value > 0) {
      *value = parsed_value;
      return true;
    }
    std::cout << "Ошибка: введите положительное целое число.\n";
  }
}

bool ReadNonNegativeInt(const std::string& prompt, int* value) {
  while (true) {
    int parsed_value{0};
    if (!ReadInt(prompt, &parsed_value)) {
      return false;
    }
    if (parsed_value >= 0) {
      *value = parsed_value;
      return true;
    }
    std::cout << "Ошибка: введите неотрицательное целое число.\n";
  }
}

bool ReadIntRange(const std::string& prompt, int min_value, int max_value,
                  int* value) {
  while (true) {
    int parsed_value{0};
    if (!ReadInt(prompt, &parsed_value)) {
      return false;
    }
    if (parsed_value >= min_value && parsed_value <= max_value) {
      *value = parsed_value;
      return true;
    }
    std::cout << "Ошибка: введите число от " << min_value << " до " << max_value
              << ".\n";
  }
}

bool ReadGenerationParameters(int* count, int* min_value, int* max_value) {
  if (!ReadPositiveInt("Количество чисел: ", count) ||
      !ReadInt("Минимальное случайное число: ", min_value) ||
      !ReadInt("Максимальное случайное число: ", max_value)) {
    return false;
  }
  while (*min_value > *max_value) {
    std::cout << "Ошибка: минимум не может быть больше максимума.\n";
    if (!ReadInt("Введите минимум: ", min_value) ||
        !ReadInt("Введите максимум: ", max_value)) {
      return false;
    }
  }
  return true;
}

int main() {
  std::setlocale(LC_ALL, "Russian");
  while (true) {
    std::cout << "\nЛабораторная работа №5. Файлы\n"
                 "1. Задание 1: произведение нечетных отрицательных чисел\n"
                 "2. Задание 2: матрица и обмен min/max по столбцам\n"
                 "3. Задание 3: статистика багажа пассажиров\n"
                 "4. Задание 4: сумма квадратов элементов\n"
                 "5. Задание 5: произведение элементов\n"
                 "6. Задание 6: переписать строки длины m\n"
                 "0. Выход\n";
    int choice{0};
    if (!ReadIntRange("Выберите пункт меню (0-6): ", 0, 6, &choice)) {
      std::cout << "\nВвод завершен. До свидания!\n";
      return 0;
    }
    if (choice == 0) {
      std::cout << "До свидания!\n";
      return 0;
    }

    bool completed{false};
    switch (choice) {
      case 1:
      case 2:
      case 4:
      case 5: {
        int count{0};
        int min_value{0};
        int max_value{0};
        if (!ReadGenerationParameters(&count, &min_value, &max_value)) {
          if (std::cin.eof()) {
            std::cout << "\nВвод завершен. До свидания!\n";
            return 0;
          }
          break;
        }
        if (choice == 1) {
          completed = FileTasks::GenerateTask1File(count, min_value, max_value);
          if (completed) {
            completed = FileTasks::SolveTask1();
          }
        } else if (choice == 2) {
          completed = FileTasks::GenerateTask2File(count, min_value, max_value);
          if (completed) {
            int size{0};
            if (!ReadPositiveInt("Введите размер матрицы n: ", &size)) {
              std::cout << "\nВвод завершен. До свидания!\n";
              return 0;
            }
            completed = FileTasks::SolveTask2(size);
          }
        } else if (choice == 4) {
          completed = FileTasks::GenerateTask4File(count, min_value, max_value);
          if (completed) {
            completed = FileTasks::SolveTask4();
          }
        } else {
          completed = FileTasks::GenerateTask5File(count, min_value, max_value);
          if (completed) {
            completed = FileTasks::SolveTask5();
          }
        }
        break;
      }
      case 3: {
        int passenger_count{0};
        if (!ReadPositiveInt("Количество пассажиров: ", &passenger_count)) {
          std::cout << "\nВвод завершен. До свидания!\n";
          return 0;
        }
        std::vector<std::int32_t> luggage_counts{};
        luggage_counts.reserve(static_cast<std::size_t>(passenger_count));
        for (int passenger = 0; passenger < passenger_count; ++passenger) {
          int luggage_count{0};
          if (!ReadNonNegativeInt(
                  "Количество единиц багажа пассажира " +
                      std::to_string(passenger + 1) + ": ",
                  &luggage_count)) {
            std::cout << "\nВвод завершен. До свидания!\n";
            return 0;
          }
          luggage_counts.push_back(static_cast<std::int32_t>(luggage_count));
        }
        completed = FileTasks::GenerateTask3File(luggage_counts);
        if (completed) {
          completed = FileTasks::SolveTask3();
        }
        break;
      }
      case 6: {
        int length{0};
        if (!ReadNonNegativeInt("Введите длину строки m: ", &length)) {
          std::cout << "\nВвод завершен. До свидания!\n";
          return 0;
        }
        completed = FileTasks::SolveTask6(length);
        break;
      }
      default:
        return 1;
    }
    if (!completed && std::cin.eof()) {
      std::cout << "\nВвод завершен. До свидания!\n";
      return 0;
    }
  }
}
