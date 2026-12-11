#include "lab5.h"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace lab5 {
namespace {

int RandomInt(int min_value, int max_value) {
  static std::mt19937 generator(std::random_device{}());
  std::uniform_int_distribution<int> distribution(min_value, max_value);
  return distribution(generator);
}

}  // namespace

void Lab5::FillBinaryInts(const std::string& file_name, int count) {
  std::ofstream out(file_name, std::ios::binary);
  for (int i = 0; i < count; ++i) {
    int value = RandomInt(-10, 10);
    out.write(reinterpret_cast<const char*>(&value), sizeof(value));
  }
}

void Lab5::Task1(const std::string& in_file, const std::string& out_file) {
  std::ifstream in(in_file, std::ios::binary);
  std::vector<int> values;
  int value = 0;
  while (in.read(reinterpret_cast<char*>(&value), sizeof(value))) {
    values.push_back(value);
  }

  std::vector<int> result;
  for (int number : values) {
    if (std::find(result.begin(), result.end(), number) == result.end()) {
      result.push_back(number);
    }
  }

  std::ofstream out(out_file, std::ios::binary);
  for (int number : result) {
    out.write(reinterpret_cast<const char*>(&number), sizeof(number));
  }
}

void Lab5::FillMatrixFile(const std::string& file_name, int count) {
  std::ofstream out(file_name, std::ios::binary);
  for (int i = 0; i < count; ++i) {
    int value = RandomInt(-30, 30);
    out.write(reinterpret_cast<const char*>(&value), sizeof(value));
  }
}

void Lab5::Task2(const std::string& file_name) {
  std::ifstream in(file_name, std::ios::binary);
  int matrix[kMatrixSize][kMatrixSize] = {};
  int value = 0;
  int index = 0;
  while (in.read(reinterpret_cast<char*>(&value), sizeof(value)) &&
         index < kMatrixSize * kMatrixSize) {
    matrix[index / kMatrixSize][index % kMatrixSize] = value;
    ++index;
  }

  for (int i = 0; i < kMatrixSize; ++i) {
    for (int j = 0; j < kMatrixSize; ++j) {
      if (matrix[i][j] % 2 != 0) {
        matrix[i][j] = FirstDigit(matrix[i][j]);
      }
    }
  }

  for (int i = 0; i < kMatrixSize; ++i) {
    for (int j = 0; j < kMatrixSize; ++j) {
      std::cout << matrix[i][j] << ' ';
    }
    std::cout << '\n';
  }
}

void Lab5::FillToysFile(const std::string& file_name) {
  const Toy kToys[] = {
      {{"Мяч"}, 150, 1, 6},
      {{"Кукла"}, 400, 4, 8},
      {{"Конструктор"}, 900, 2, 10},
      {{"Машинка"}, 250, 2, 5},
      {{"Пирамидка"}, 120, 2, 3},
      {{"Кубики"}, 300, 3, 7},
  };

  std::ofstream out(file_name, std::ios::binary);
  for (const Toy& toy : kToys) {
    out.write(reinterpret_cast<const char*>(&toy), sizeof(toy));
  }
}

void Lab5::Task3(const std::string& file_name) {
  std::ifstream in(file_name, std::ios::binary);
  Toy toy;
  int best_index = -1;
  int best_price = -1;
  int index = 0;
  while (in.read(reinterpret_cast<char*>(&toy), sizeof(toy))) {
    if (toy.min_age <= 2 && toy.max_age >= 3 && toy.price > best_price) {
      best_index = index;
      best_price = toy.price;
    }
    ++index;
  }

  if (best_index == -1) {
    std::cout << "Игрушек для детей 2-3 лет не найдено.\n";
    return;
  }

  in.clear();
  in.seekg(0, std::ios::beg);
  index = 0;
  while (in.read(reinterpret_cast<char*>(&toy), sizeof(toy))) {
    if (index == best_index) {
      std::cout << toy.name << ", цена " << toy.price << " руб.\n";
      break;
    }
    ++index;
  }
}

void Lab5::FillTextIntsOnePerLine(const std::string& file_name, int count,
                                  int last_digit) {
  std::ofstream out(file_name);
  for (int i = 1; i < count; ++i) {
    out << RandomInt(10, 99) << '\n';
  }
  out << last_digit + 10 * RandomInt(1, 9) << '\n';
}

int Lab5::Task4(const std::string& file_name, int digit) {
  std::ifstream in(file_name);
  int sum = 0;
  int value = 0;
  while (in >> value) {
    if (value % 10 == digit) {
      sum += value;
    }
  }
  return sum;
}

void Lab5::FillTextIntsManyPerLine(const std::string& file_name, int count) {
  std::ofstream out(file_name);
  for (int i = 0; i < count; ++i) {
    out << RandomInt(1, 99) << ' ';
    if ((i + 1) % 5 == 0) {
      out << '\n';
    }
  }
  out << '\n';
}

int Lab5::Task5(const std::string& file_name) {
  std::ifstream in(file_name);
  int value = 0;
  int first = 0;
  int min_value = 0;
  bool has_value = false;
  while (in >> value) {
    if (!has_value) {
      first = value;
      min_value = value;
      has_value = true;
    } else if (value < min_value) {
      min_value = value;
    }
  }
  return has_value ? first - min_value : 0;
}

void Lab5::MakeSourceText(const std::string& file_name) {
  std::ofstream out(file_name);
  out << "Привет, это текст для лабораторной!\n";
  out << "Вторая строка без запятых и точек\n";
  out << "Третья строка, с запятой!\n";
  out << "Четвертая - строка с дефисом.\n";
  out << "Пятая строка совсем без знаков\n";
}

int Lab5::Task6(const std::string& file_name, const std::string& out_file) {
  std::ifstream in(file_name);
  std::ofstream out(out_file);
  std::string line;
  int count = 0;
  while (std::getline(in, line)) {
    bool has_punctuation = false;
    for (char symbol : line) {
      if (IsPunctuation(symbol)) {
        has_punctuation = true;
        break;
      }
    }
    if (!has_punctuation) {
      out << line << '\n';
      ++count;
    }
  }
  return count;
}

void Lab5::PrintBinaryInts(const std::string& file_name,
                           const std::string& label) {
  std::ifstream in(file_name, std::ios::binary);
  std::cout << "  " << label << '\n';
  int value = 0;
  bool first = true;
  while (in.read(reinterpret_cast<char*>(&value), sizeof(value))) {
    if (!first) {
      std::cout << ' ';
    }
    std::cout << value;
    first = false;
  }
  if (first) {
    std::cout << "(файл пуст)";
  }
  std::cout << '\n';
}

void Lab5::PrintToyRecords(const std::string& file_name,
                           const std::string& label) {
  std::ifstream in(file_name, std::ios::binary);
  std::cout << "  " << label << '\n';
  Toy toy;
  bool first = true;
  while (in.read(reinterpret_cast<char*>(&toy), sizeof(toy))) {
    std::cout << "    " << toy.name << ", " << toy.price << " руб., "
              << toy.min_age << "-" << toy.max_age << " лет\n";
    first = false;
  }
  if (first) {
    std::cout << "    (файл пуст)\n";
  }
}

void Lab5::PrintMatrixFile(const std::string& file_name,
                           const std::string& label) {
  std::ifstream in(file_name, std::ios::binary);
  std::vector<int> values;
  int value = 0;
  while (in.read(reinterpret_cast<char*>(&value), sizeof(value))) {
    values.push_back(value);
  }

  std::cout << "  " << label << '\n';
  int index = 0;
  for (int i = 0; i < kMatrixSize; ++i) {
    std::cout << "    ";
    for (int j = 0; j < kMatrixSize; ++j) {
      int element = 0;
      if (index < static_cast<int>(values.size())) {
        element = values[index];
      }
      std::cout << element << ' ';
      ++index;
    }
    std::cout << '\n';
  }
}

void Lab5::PrintTextFile(const std::string& file_name,
                         const std::string& label) {
  std::ifstream in(file_name);
  std::cout << "  " << label << '\n';
  std::string line;
  bool first = true;
  while (std::getline(in, line)) {
    std::cout << "    " << line << '\n';
    first = false;
  }
  if (first) {
    std::cout << "    (файл пуст)\n";
  }
}

int Lab5::FirstDigit(int value) {
  int first = value < 0 ? -value : value;
  while (first >= 10) {
    first /= 10;
  }
  return first;
}

bool Lab5::IsPunctuation(char symbol) {
  return symbol == '.' || symbol == ',' || symbol == '!' || symbol == '?' ||
         symbol == ';' || symbol == ':' || symbol == '-' || symbol == '(' ||
         symbol == ')' || symbol == '"' || symbol == '\'';
}

}  // namespace lab5