#ifndef CPP_FILE_TASKS_H_
#define CPP_FILE_TASKS_H_

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

class FileTasks {
 public:
  static bool GenerateTask1File(int count, int min_value, int max_value);
  static bool SolveTask1();
  static bool GenerateTask2File(int count, int min_value, int max_value);
  static bool SolveTask2(int size);
  static bool GenerateTask3File(
      const std::vector<std::int32_t>& luggage_counts);
  static bool SolveTask3();
  static bool GenerateTask4File(int count, int min_value, int max_value);
  static bool SolveTask4();
  static bool GenerateTask5File(int count, int min_value, int max_value);
  static bool SolveTask5();
  static bool SolveTask6(int length);

 private:
  static bool ReportFileError(const std::string& filename);
  static bool ReadGeneratedValues(std::vector<std::int32_t>* values, int count,
                                  int min_value, int max_value);
  static bool ReadBinaryIntegers(const std::string& filename,
                                 std::vector<std::int32_t>* values);
  static bool ReadTextIntegers(const std::string& filename,
                               std::vector<std::int32_t>* values);
  static bool CountUtf8Characters(const std::string& text,
                                  std::size_t* character_count);
  static bool AddChecked(std::int64_t left, std::int64_t right,
                         std::int64_t* result);
  static bool MultiplyChecked(std::int64_t left, std::int64_t right,
                              std::int64_t* result);
  static void PrintMatrix(const std::vector<std::vector<std::int32_t>>& matrix);

  static constexpr int kLuggageNameSize{32};

  struct LuggageItem {
    char name[kLuggageNameSize]{};
    double weight{0.0};
  };

  struct PassengerRecord {
    std::vector<LuggageItem> luggage{};
  };
};

#endif 
