#ifndef SRC_S21_MATRIX_OOP_H_
#define SRC_S21_MATRIX_OOP_H_

#include <cmath>

class S21Matrix {
 private:
  int rows_, cols_;
  double **matrix_;
  void AllocateMemory();
  void Swap(S21Matrix &other);
  void FreeMemory();

 public:
  // Вложенные классы исключений
  class Exception {
    const char *message_;

   public:
    explicit Exception(const char *msg) : message_(msg) {}
    const char *what() const { return message_; }
  };

  class InvalidArgument : public Exception {
   public:
    InvalidArgument() : Exception("Invalid argument") {}
    explicit InvalidArgument(const char *msg) : Exception(msg) {}
  };

  class LogicError : public Exception {
   public:
    LogicError() : Exception("Logic error") {}
    explicit LogicError(const char *msg) : Exception(msg) {}
  };

  class OutOfRange : public Exception {
   public:
    OutOfRange() : Exception("Out of range") {}
    explicit OutOfRange(const char *msg) : Exception(msg) {}
  };

  // Константы
  static constexpr double EPSILON = 1e-7;
  static constexpr int NUMBER = 1;  // Изменено с 10 на 1

  // Методы доступа
  void SetRows(int rows);
  void SetCols(int cols);
  int GetRows() const;
  int GetCols() const;

  // Основной функционал
  void CheckMatrix(const S21Matrix &other) const;
  bool EqMatrix(const S21Matrix &other) const;
  void SumMatrix(const S21Matrix &other);
  void SubMatrix(const S21Matrix &other);
  void MulNumber(const double number);
  void MulMatrix(const S21Matrix &other);
  double Determinant() const;
  S21Matrix Transpose() const;
  S21Matrix CalcComplements() const;
  S21Matrix MinorMatrix(int row, int column) const;  // Добавлено объявление
  S21Matrix InverseMatrix() const;

  // Конструкторы/деструкторы
  S21Matrix();
  S21Matrix(int rows, int cols);
  S21Matrix(const S21Matrix &other);
  S21Matrix(S21Matrix &&other);
  ~S21Matrix();

  // Операторы
  bool operator==(const S21Matrix &other) const;
  S21Matrix operator+(const S21Matrix &other) const;
  S21Matrix operator-(const S21Matrix &other) const;
  S21Matrix operator*(const S21Matrix &other) const;
  S21Matrix operator*(const double number) const;
  S21Matrix &operator=(const S21Matrix &other);
  S21Matrix &operator=(S21Matrix &&other);
  S21Matrix &operator+=(const S21Matrix &other);
  S21Matrix &operator-=(const S21Matrix &other);
  S21Matrix &operator*=(const S21Matrix &other);
  S21Matrix &operator*=(const double number);
  double &operator()(int row, int col);
  const double &operator()(int row, int col) const;

  // Friend оператор для коммутативности умножения на число
  friend S21Matrix operator*(double number, const S21Matrix &matrix) {
    return matrix * number;
  }
};

#endif  // SRC_S21_MATRIX_OOP_H_
