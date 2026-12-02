#include "file_tasks.h"

#include <cmath>
#include <cstring>
#include <fstream>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <utility>
#include <vector>

bool FileTasks::GenerateTask1File(int count, int min_value, int max_value) {
  std::vector<std::int32_t> values{};
  if (!ReadGeneratedValues(&values, count, min_value, max_value)) {
    return false;
  }
  std::ofstream file{"task1.bin", std::ios::binary};
  if (!file) {
    return ReportFileError("task1.bin");
  }
  file.write(reinterpret_cast<const char*>(values.data()),
             static_cast<std::streamsize>(values.size() * sizeof(values[0])));
  if (!file) {
    return ReportFileError("task1.bin");
  }
  std::cout << "Создан task1.bin, элементов: " << values.size() << '\n';
  return true;
}

bool FileTasks::SolveTask1() {
  std::vector<std::int32_t> values{};
  if (!ReadBinaryIntegers("task1.bin", &values)) {
    return false;
  }
  std::int64_t product{1};
  bool found{false};
  for (const std::int32_t value : values) {
    if (value < 0 && value % 2 != 0) {
      if (!MultiplyChecked(product, value, &product)) {
        std::cout << "Ошибка: произведение не помещается в int64_t.\n";
        return false;
      }
      found = true;
    }
  }
  if (found) {
    std::cout << "Произведение нечетных отрицательных элементов: " << product
              << '\n';
  } else {
    std::cout << "В файле нет нечетных отрицательных элементов.\n";
  }
  return true;
}

bool FileTasks::GenerateTask2File(int count, int min_value, int max_value) {
  std::vector<std::int32_t> values{};
  if (!ReadGeneratedValues(&values, count, min_value, max_value)) {
    return false;
  }
  std::ofstream file{"task2.bin", std::ios::binary};
  if (!file) {
    return ReportFileError("task2.bin");
  }
  file.write(reinterpret_cast<const char*>(values.data()),
             static_cast<std::streamsize>(values.size() * sizeof(values[0])));
  if (!file) {
    return ReportFileError("task2.bin");
  }
  std::cout << "Создан task2.bin, элементов: " << values.size() << '\n';
  return true;
}

bool FileTasks::SolveTask2(int size) {
  std::vector<std::int32_t> values{};
  if (!ReadBinaryIntegers("task2.bin", &values)) {
    return false;
  }

  const std::size_t matrix_size{static_cast<std::size_t>(size)};
  std::vector<std::vector<std::int32_t>> matrix(
      matrix_size, std::vector<std::int32_t>(matrix_size, 0));
  for (std::size_t index = 0;
       index < matrix_size * matrix_size && index < values.size(); ++index) {
    matrix[index / matrix_size][index % matrix_size] = values[index];
  }

  for (std::size_t column = 0; column < matrix_size; ++column) {
    std::size_t min_row{0};
    std::size_t max_row{0};
    for (std::size_t row = 1; row < matrix_size; ++row) {
      if (matrix[row][column] < matrix[min_row][column]) {
        min_row = row;
      }
      if (matrix[row][column] > matrix[max_row][column]) {
        max_row = row;
      }
    }
    std::swap(matrix[min_row][column], matrix[max_row][column]);
  }

  std::cout << "Матрица после обмена минимума и максимума в каждом столбце:\n";
  PrintMatrix(matrix);
  if (values.size() < matrix_size * matrix_size) {
    std::cout << "Недостающие элементы заполнены нулями.\n";
  }
  return true;
}

bool FileTasks::GenerateTask3File(
    const std::vector<std::int32_t>& luggage_counts) {
  const std::vector<std::string> names{"чемодан", "сумка", "коробка", "рюкзак",
                                       "портфель"};
  std::random_device random_device{};
  std::mt19937 generator{random_device()};
  std::uniform_int_distribution<int> name_distribution(
      0, static_cast<int>(names.size()) - 1);
  std::uniform_int_distribution<int> weight_distribution(1, 300);
  std::ofstream file{"task3.bin", std::ios::binary};
  if (!file) {
    return ReportFileError("task3.bin");
  }

  for (const std::int32_t item_count : luggage_counts) {
    PassengerRecord passenger{};
    passenger.luggage.reserve(static_cast<std::size_t>(item_count));
    for (std::int32_t item = 0; item < item_count; ++item) {
      LuggageItem luggage{};
      const std::string& name =
          names[static_cast<std::size_t>(name_distribution(generator))];
      std::memcpy(luggage.name, name.c_str(), name.size() + 1);
      luggage.weight =
          static_cast<double>(weight_distribution(generator)) / 10.0;
      passenger.luggage.push_back(luggage);
    }

    const std::int32_t serialized_count{
        static_cast<std::int32_t>(passenger.luggage.size())};
    file.write(reinterpret_cast<const char*>(&serialized_count),
               sizeof(serialized_count));
    if (!file) {
      return ReportFileError("task3.bin");
    }
    for (const LuggageItem& luggage : passenger.luggage) {
      file.write(reinterpret_cast<const char*>(&luggage), sizeof(luggage));
      if (!file) {
        return ReportFileError("task3.bin");
      }
    }
  }
  std::cout << "Создан task3.bin, пассажиров: " << luggage_counts.size()
            << '\n';
  return true;
}

bool FileTasks::SolveTask3() {
  std::ifstream file{"task3.bin", std::ios::binary};
  if (!file) {
    return ReportFileError("task3.bin");
  }
  std::int64_t passengers_with_more_than_two{0};
  std::int64_t passengers_with_more_than_average{0};
  std::int64_t total_items{0};
  std::int64_t passenger_count{0};
  const auto read_passenger = [&file](PassengerRecord* passenger,
                                      bool* eof) {
    *eof = false;
    std::int32_t item_count{0};
    file.read(reinterpret_cast<char*>(&item_count), sizeof(item_count));
    if (!file) {
      if (file.eof() && file.gcount() == 0) {
        *eof = true;
        return true;
      }
      std::cout << "Ошибка: повреждена запись пассажира в task3.bin.\n";
      return false;
    }
    if (item_count < 0) {
      std::cout << "Ошибка: повреждена запись пассажира в task3.bin.\n";
      return false;
    }

    const std::streampos data_start{file.tellg()};
    file.seekg(0, std::ios::end);
    const std::streampos file_end{file.tellg()};
    if (data_start == std::streampos(-1) || file_end == std::streampos(-1) ||
        !file.seekg(data_start)) {
      std::cout << "Ошибка: не удалось проверить task3.bin.\n";
      return false;
    }
    const std::streamoff remaining{file_end - data_start};
    if (static_cast<std::streamoff>(item_count) >
        remaining / static_cast<std::streamoff>(sizeof(LuggageItem))) {
      std::cout << "Ошибка: неполная запись багажа в task3.bin.\n";
      return false;
    }

    passenger->luggage.clear();
    passenger->luggage.resize(static_cast<std::size_t>(item_count));
    for (LuggageItem& luggage : passenger->luggage) {
      if (!file.read(reinterpret_cast<char*>(&luggage), sizeof(luggage))) {
        std::cout << "Ошибка: неполная запись багажа в task3.bin.\n";
        return false;
      }
      if (std::memchr(luggage.name, '\0', kLuggageNameSize) == nullptr ||
          !std::isfinite(luggage.weight) || luggage.weight < 0) {
        std::cout << "Ошибка: повреждены сведения о багаже в task3.bin.\n";
        return false;
      }
    }
    return true;
  };

  while (true) {
    PassengerRecord passenger{};
    bool eof{false};
    if (!read_passenger(&passenger, &eof)) {
      return false;
    }
    if (eof) {
      break;
    }
    ++passenger_count;
    total_items += static_cast<std::int64_t>(passenger.luggage.size());
    if (passenger.luggage.size() > 2) {
      ++passengers_with_more_than_two;
    }
  }
  if (passenger_count == 0) {
    std::cout << "Ошибка: task3.bin не содержит пассажиров.\n";
    return false;
  }

  const double average{static_cast<double>(total_items) /
                       static_cast<double>(passenger_count)};
  file.clear();
  file.seekg(0);
  while (true) {
    PassengerRecord passenger{};
    bool eof{false};
    if (!read_passenger(&passenger, &eof)) {
      return false;
    }
    if (eof) {
      break;
    }
    if (passenger.luggage.size() > average) {
      ++passengers_with_more_than_average;
    }
  }
  std::cout << "Пассажиров с более чем двумя единицами багажа: "
            << passengers_with_more_than_two << '\n'
            << "Среднее количество единиц багажа: " << average << '\n'
            << "Пассажиров с количеством багажа выше среднего: "
            << passengers_with_more_than_average << '\n';
  return true;
}

bool FileTasks::GenerateTask4File(int count, int min_value, int max_value) {
  std::vector<std::int32_t> values{};
  if (!ReadGeneratedValues(&values, count, min_value, max_value)) {
    return false;
  }
  std::ofstream file{"task4.txt"};
  if (!file) {
    return ReportFileError("task4.txt");
  }
  for (const std::int32_t value : values) {
    file << value << '\n';
  }
  if (!file) {
    return ReportFileError("task4.txt");
  }
  std::cout << "Создан task4.txt, элементов: " << values.size() << '\n';
  return true;
}

bool FileTasks::SolveTask4() {
  std::vector<std::int32_t> values{};
  if (!ReadTextIntegers("task4.txt", &values)) {
    return false;
  }
  std::int64_t sum{0};
  for (const std::int32_t value : values) {
    const std::int64_t square{static_cast<std::int64_t>(value) * value};
    if (!AddChecked(sum, square, &sum)) {
      std::cout << "Ошибка: сумма квадратов не помещается в int64_t.\n";
      return false;
    }
  }
  std::cout << "Сумма квадратов элементов: " << sum << '\n';
  return true;
}

bool FileTasks::GenerateTask5File(int count, int min_value, int max_value) {
  std::vector<std::int32_t> values{};
  if (!ReadGeneratedValues(&values, count, min_value, max_value)) {
    return false;
  }
  std::ofstream file{"task5.txt"};
  if (!file) {
    return ReportFileError("task5.txt");
  }
  for (std::size_t index = 0; index < values.size(); ++index) {
    file << values[index] << (index % 5 == 4 ? '\n' : ' ');
  }
  if (values.size() % 5 != 0) {
    file << '\n';
  }
  if (!file) {
    return ReportFileError("task5.txt");
  }
  std::cout << "Создан task5.txt, элементов: " << values.size() << '\n';
  return true;
}

bool FileTasks::SolveTask5() {
  std::vector<std::int32_t> values{};
  if (!ReadTextIntegers("task5.txt", &values)) {
    return false;
  }
  std::int64_t product{1};
  for (const std::int32_t value : values) {
    if (!MultiplyChecked(product, value, &product)) {
      std::cout << "Ошибка: произведение не помещается в int64_t.\n";
      return false;
    }
  }
  std::cout << "Произведение элементов: " << product << '\n';
  return true;
}

bool FileTasks::SolveTask6(int length) {
  std::ifstream input{"task6_input.txt"};
  if (!input) {
    return ReportFileError("task6_input.txt");
  }
  std::ofstream output{"task6_output.txt"};
  if (!output) {
    return ReportFileError("task6_output.txt");
  }

  std::string line{};
  std::int64_t copied_lines{0};
  while (std::getline(input, line)) {
    std::size_t character_count{0};
    if (!CountUtf8Characters(line, &character_count)) {
      std::cout << "Ошибка: строка в task6_input.txt не является корректным "
                   "текстом UTF-8.\n";
      return false;
    }
    if (character_count == static_cast<std::size_t>(length)) {
      output << line << '\n';
      ++copied_lines;
    }
  }
  if (!input.eof()) {
    std::cout << "Ошибка чтения файла task6_input.txt.\n";
    return false;
  }
  if (!output) {
    return ReportFileError("task6_output.txt");
  }
  std::cout << "В task6_output.txt записано строк: " << copied_lines << '\n';
  return true;
}

bool FileTasks::ReportFileError(const std::string& filename) {
  std::cerr << "Ошибка при работе с файлом " << filename << ".\n";
  return false;
}

bool FileTasks::ReadGeneratedValues(std::vector<std::int32_t>* values,
                                    int count, int min_value, int max_value) {
  std::random_device random_device{};
  std::mt19937 generator{random_device()};
  std::uniform_int_distribution<std::int32_t> distribution(min_value,
                                                           max_value);
  values->clear();
  values->reserve(static_cast<std::size_t>(count));
  for (int index = 0; index < count; ++index) {
    values->push_back(distribution(generator));
  }
  return true;
}

bool FileTasks::ReadBinaryIntegers(const std::string& filename,
                                   std::vector<std::int32_t>* values) {
  std::ifstream file{filename, std::ios::binary};
  if (!file) {
    return ReportFileError(filename);
  }
  std::int32_t value{0};
  while (file.read(reinterpret_cast<char*>(&value), sizeof(value))) {
    values->push_back(value);
  }
  if (!file.eof()) {
    return ReportFileError(filename);
  }
  if (file.gcount() != 0) {
    std::cout << "Ошибка: файл " << filename
              << " содержит неполное числовое значение.\n";
    return false;
  }
  return true;
}

bool FileTasks::ReadTextIntegers(const std::string& filename,
                                 std::vector<std::int32_t>* values) {
  std::ifstream file{filename};
  if (!file) {
    return ReportFileError(filename);
  }
  std::int64_t value{0};
  while (file >> value) {
    if (value < std::numeric_limits<std::int32_t>::min() ||
        value > std::numeric_limits<std::int32_t>::max()) {
      std::cout << "Ошибка: число в " << filename
                << " выходит за диапазон int32_t.\n";
      return false;
    }
    values->push_back(static_cast<std::int32_t>(value));
  }
  if (!file.eof()) {
    std::cout << "Ошибка: в " << filename
              << " обнаружено значение, не являющееся целым числом.\n";
    return false;
  }
  if (values->empty()) {
    std::cout << "Ошибка: файл " << filename << " не содержит чисел.\n";
    return false;
  }
  return true;
}

bool FileTasks::CountUtf8Characters(const std::string& text,
                                    std::size_t* character_count) {
  *character_count = 0;
  for (std::size_t index = 0; index < text.size();) {
    const unsigned char first{static_cast<unsigned char>(text[index])};
    std::size_t sequence_size{0};
    std::uint32_t code_point{0};
    if (first <= 0x7f) {
      sequence_size = 1;
      code_point = first;
    } else if (first >= 0xc2 && first <= 0xdf) {
      sequence_size = 2;
      code_point = first & 0x1f;
    } else if (first >= 0xe0 && first <= 0xef) {
      sequence_size = 3;
      code_point = first & 0x0f;
    } else if (first >= 0xf0 && first <= 0xf4) {
      sequence_size = 4;
      code_point = first & 0x07;
    } else {
      return false;
    }
    if (index + sequence_size > text.size()) {
      return false;
    }
    for (std::size_t offset = 1; offset < sequence_size; ++offset) {
      const unsigned char continuation{
          static_cast<unsigned char>(text[index + offset])};
      if ((continuation & 0xc0) != 0x80) {
        return false;
      }
      code_point = (code_point << 6) | (continuation & 0x3f);
    }
    if ((sequence_size == 2 && code_point < 0x80) ||
        (sequence_size == 3 && code_point < 0x800) ||
        (sequence_size == 4 && code_point < 0x10000) ||
        (code_point >= 0xd800 && code_point <= 0xdfff) ||
        code_point > 0x10ffff) {
      return false;
    }
    index += sequence_size;
    ++(*character_count);
  }
  return true;
}

bool FileTasks::AddChecked(std::int64_t left, std::int64_t right,
                           std::int64_t* result) {
  if ((right > 0 && left > std::numeric_limits<std::int64_t>::max() - right) ||
      (right < 0 && left < std::numeric_limits<std::int64_t>::min() - right)) {
    return false;
  }
  *result = left + right;
  return true;
}

bool FileTasks::MultiplyChecked(std::int64_t left, std::int64_t right,
                                std::int64_t* result) {
  if (left == 0 || right == 0) {
    *result = 0;
    return true;
  }
  if ((left == -1 && right == std::numeric_limits<std::int64_t>::min()) ||
      (right == -1 && left == std::numeric_limits<std::int64_t>::min())) {
    return false;
  }
  if (left > 0) {
    if ((right > 0 &&
         left > std::numeric_limits<std::int64_t>::max() / right) ||
        (right < 0 &&
         right < std::numeric_limits<std::int64_t>::min() / left)) {
      return false;
    }
  } else if ((right > 0 &&
              left < std::numeric_limits<std::int64_t>::min() / right) ||
             (right < 0 &&
              left < std::numeric_limits<std::int64_t>::max() / right)) {
    return false;
  }
  *result = left * right;
  return true;
}

void FileTasks::PrintMatrix(
    const std::vector<std::vector<std::int32_t>>& matrix) {
  for (const std::vector<std::int32_t>& row : matrix) {
    for (const std::int32_t value : row) {
      std::cout << value << '\t';
    }
    std::cout << '\n';
  }
}
