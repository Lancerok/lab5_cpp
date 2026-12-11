#ifndef LAB5_H_
#define LAB5_H_

#include <string>

namespace lab5 {

struct Toy {
  char name[32];
  int price;
  int min_age;
  int max_age;
};

class Lab5 {
 public:
  static constexpr int kMatrixSize = 3;

  static void FillBinaryInts(const std::string& file_name, int count);
  static void Task1(const std::string& in_file, const std::string& out_file);
  static void FillMatrixFile(const std::string& file_name, int count);
  static void Task2(const std::string& file_name);
  static void FillToysFile(const std::string& file_name);
  static void Task3(const std::string& file_name);
  static void FillTextIntsOnePerLine(const std::string& file_name, int count,
                                     int last_digit);
  static int Task4(const std::string& file_name, int digit);
  static void FillTextIntsManyPerLine(const std::string& file_name, int count);
  static int Task5(const std::string& file_name);
  static void MakeSourceText(const std::string& file_name);
  static int Task6(const std::string& file_name, const std::string& out_file);

  static void PrintBinaryInts(const std::string& file_name,
                              const std::string& label);
  static void PrintToyRecords(const std::string& file_name,
                              const std::string& label);
  static void PrintMatrixFile(const std::string& file_name,
                              const std::string& label);
  static void PrintTextFile(const std::string& file_name,
                            const std::string& label);

 private:
  static int FirstDigit(int value);
  static bool IsPunctuation(char symbol);
};

}  // namespace lab5

#endif  // LAB5_H_