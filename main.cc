#include <cstdint>
#include <iostream>
#include <string>

#include "lab5.h"

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

using ::lab5::Lab5;

constexpr int64_t kMaxMenuChoice = 6;

const char kBinaryIntsFile[] = "ints.bin";
const char kBinaryIntsOut[] = "ints_no_dups.bin";
const char kMatrixFile[] = "matrix.bin";
const char kToysFile[] = "toys.bin";
const char kTextOneFile[] = "ints_one.txt";
const char kTextManyFile[] = "ints_many.txt";
const char kTextSourceFile[] = "text.txt";
const char kTextResultFile[] = "text_result.txt";

bool IsSpace(char symbol) {
  return symbol == ' ' || symbol == '\t' || symbol == '\r' || symbol == '\n';
}

bool IsDigit(char symbol) { return symbol >= '0' && symbol <= '9'; }

bool ReadInt64(const std::string& prompt, int64_t min_value, int64_t max_value,
               int64_t* value) {
  std::cout << prompt << std::flush;
  std::string line;
  if (!std::getline(std::cin, line)) {
    return false;
  }

  size_t pos = 0;
  while (pos < line.size() && IsSpace(line[pos])) {
    ++pos;
  }
  bool negative = false;
  if (pos < line.size() && (line[pos] == '-' || line[pos] == '+')) {
    negative = line[pos] == '-';
    ++pos;
  }

  int64_t parsed = 0;
  int digit_count = 0;
  bool too_long = false;
  while (pos < line.size() && IsDigit(line[pos])) {
    if (digit_count < 18) {
      parsed = parsed * 10 + (line[pos] - '0');
      ++digit_count;
    } else {
      too_long = true;
    }
    ++pos;
  }
  while (pos < line.size() && IsSpace(line[pos])) {
    ++pos;
  }

  if (digit_count == 0 || pos != line.size()) {
    std::cout << "  Ошибка: нужно ввести целое число.\n";
    return false;
  }
  if (negative) {
    parsed = -parsed;
  }
  if (too_long || parsed < min_value || parsed > max_value) {
    std::cout << "  Ошибка: значение должно быть в диапазоне [" << min_value
              << "; " << max_value << "].\n";
    return false;
  }
  *value = parsed;
  return true;
}

void PrintMenu() {
  std::cout << "\n=== Лабораторная работа 5, вариант 13: файлы ===\n"
            << "  1. Задание 1: убрать повторы из бинарного файла\n"
            << "  2. Задание 2: матрица, нечётные заменить первой цифрой\n"
            << "  3. Задание 3: самая дорогая игрушка для 2-3 лет\n"
            << "  4. Задание 4: сумма чисел, оканчивающихся на цифру\n"
            << "  5. Задание 5: разность первого и минимального\n"
            << "  6. Задание 6: строки без знаков препинания\n"
            << "  0. Выход\n";
}

void RunTask1() {
  std::cout << "  Создаётся файл: " << kBinaryIntsFile << " (бинарный, 12 чисел)\n";
  Lab5::FillBinaryInts(kBinaryIntsFile, 12);
  Lab5::PrintBinaryInts(kBinaryIntsFile, "Содержимое ints.bin:");

  Lab5::Task1(kBinaryIntsFile, kBinaryIntsOut);
  std::cout << "  Создаётся файл: " << kBinaryIntsOut
            << " (без повторных чисел, порядок сохранён)\n";
  Lab5::PrintBinaryInts(kBinaryIntsOut, "Содержимое ints_no_dups.bin:");
}

void RunTask2() {
  std::cout << "  Создаётся файл: " << kMatrixFile
            << " (бинарный, " << Lab5::kMatrixSize * Lab5::kMatrixSize
            << " чисел)\n";
  Lab5::FillMatrixFile(kMatrixFile, Lab5::kMatrixSize * Lab5::kMatrixSize);
  Lab5::PrintMatrixFile(kMatrixFile, "Матрица из matrix.bin (до замены):");

  std::cout << "  Матрица после замены нечётных элементов первой цифрой:\n";
  Lab5::Task2(kMatrixFile);
}

void RunTask3() {
  std::cout << "  Создаётся файл: " << kToysFile
            << " (бинарный, записи struct Toy)\n";
  Lab5::FillToysFile(kToysFile);
  Lab5::PrintToyRecords(kToysFile, "Содержимое toys.bin:");

  std::cout << "  Самая дорогая игрушка для детей 2-3 лет:\n";
  Lab5::Task3(kToysFile);
}

void RunTask4() {
  int64_t digit = 0;
  if (!ReadInt64("  Введите цифру [0..9]: ", 0, 9, &digit)) {
    return;
  }
  std::cout << "  Создаётся файл: " << kTextOneFile
            << " (текстовый, по одному числу в строке)\n";
  Lab5::FillTextIntsOnePerLine(kTextOneFile, 10, static_cast<int>(digit));
  Lab5::PrintTextFile(kTextOneFile, "Содержимое ints_one.txt:");

  int sum = Lab5::Task4(kTextOneFile, static_cast<int>(digit));
  std::cout << "  Сумма чисел, оканчивающихся на " << digit << ": " << sum
            << '\n';
}

void RunTask5() {
  std::cout << "  Создаётся файл: " << kTextManyFile
            << " (текстовый, по несколько чисел в строке)\n";
  Lab5::FillTextIntsManyPerLine(kTextManyFile, 15);
  Lab5::PrintTextFile(kTextManyFile, "Содержимое ints_many.txt:");

  int difference = Lab5::Task5(kTextManyFile);
  std::cout << "  Разность первого и минимального элементов: " << difference
            << '\n';
}

void RunTask6() {
  std::cout << "  Создаётся файл: " << kTextSourceFile << " (текстовый)\n";
  Lab5::MakeSourceText(kTextSourceFile);
  Lab5::PrintTextFile(kTextSourceFile, "Содержимое text.txt:");

  int count = Lab5::Task6(kTextSourceFile, kTextResultFile);
  std::cout << "  Создаётся файл: " << kTextResultFile
            << " (только строки без знаков препинания)\n";
  Lab5::PrintTextFile(kTextResultFile, "Содержимое text_result.txt:");
  std::cout << "  Строк без знаков препинания: " << count << '\n';
}

}  // namespace

int main() {
#ifdef _WIN32
  SetConsoleOutputCP(CP_UTF8);
#endif

  bool running = true;
  while (running) {
    PrintMenu();
    int64_t choice = 0;
    if (!ReadInt64("Ваш выбор: ", 0, kMaxMenuChoice, &choice)) {
      running = !std::cin.eof();
      continue;
    }
    switch (choice) {
      case 0:
        running = false;
        break;
      case 1:
        RunTask1();
        break;
      case 2:
        RunTask2();
        break;
      case 3:
        RunTask3();
        break;
      case 4:
        RunTask4();
        break;
      case 5:
        RunTask5();
        break;
      case 6:
        RunTask6();
        break;
      default:
        std::cout << "  Ошибка: неизвестное действие.\n";
        break;
    }
  }
  std::cout << "\nРабота программы завершена.\n";
  return 0;
}