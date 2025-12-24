#include <cmath>

#include "s21_matrix_oop.h"

void S21Matrix::CheckMatrix(const S21Matrix &other) const {
  // Сначала проверяем размеры
  if (rows_ <= 0 || cols_ <= 0 || other.rows_ <= 0 || other.cols_ <= 0) {
    throw InvalidArgument("Matrix dimensions must be positive");
  }

  // Затем проверяем, что размеры совпадают
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    throw InvalidArgument("Matrix dimensions mismatch");
  }

  // И только потом проверяем указатели
  if (matrix_ == nullptr || other.matrix_ == nullptr) {
    throw LogicError("Matrix memory is not allocated");
  }
}

bool S21Matrix::EqMatrix(const S21Matrix &other) const {
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    return false;
  }

  if (matrix_ == nullptr || other.matrix_ == nullptr) {
    return false;
  }

  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      if (fabs(matrix_[i][j] - other.matrix_[i][j]) > EPSILON) {
        return false;
      }
    }
  }
  return true;
}

void S21Matrix::SumMatrix(const S21Matrix &other) {
  // Проверяем базовую валидность
  if (matrix_ == nullptr || other.matrix_ == nullptr) {
    throw LogicError("Matrix memory is not allocated");
  }

  // Проверяем размеры для сложения
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    throw InvalidArgument("Matrix dimensions mismatch for addition");
  }

  // Проверяем, что размеры положительные
  if (rows_ <= 0 || cols_ <= 0 || other.rows_ <= 0 || other.cols_ <= 0) {
    throw InvalidArgument("Matrix dimensions must be positive");
  }

  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      matrix_[i][j] += other.matrix_[i][j];
    }
  }
}

void S21Matrix::SubMatrix(const S21Matrix &other) {
  // Проверяем базовую валидность
  if (matrix_ == nullptr || other.matrix_ == nullptr) {
    throw LogicError("Matrix memory is not allocated");
  }

  // Проверяем размеры для вычитания
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    throw InvalidArgument("Matrix dimensions mismatch for subtraction");
  }

  // Проверяем, что размеры положительные
  if (rows_ <= 0 || cols_ <= 0 || other.rows_ <= 0 || other.cols_ <= 0) {
    throw InvalidArgument("Matrix dimensions must be positive");
  }

  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      matrix_[i][j] -= other.matrix_[i][j];
    }
  }
}

void S21Matrix::MulNumber(const double number) {
  if (matrix_ == nullptr) {
    throw LogicError("Matrix memory is not allocated");
  }

  if (rows_ <= 0 || cols_ <= 0) {
    throw InvalidArgument("Matrix dimensions must be positive");
  }

  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      matrix_[i][j] *= number;
    }
  }
}

void S21Matrix::MulMatrix(const S21Matrix &other) {
  if (matrix_ == nullptr || other.matrix_ == nullptr) {
    throw LogicError("Matrix memory is not allocated");
  }

  if (rows_ <= 0 || cols_ <= 0 || other.rows_ <= 0 || other.cols_ <= 0) {
    throw InvalidArgument("Matrix dimensions must be positive");
  }

  if (cols_ != other.rows_) {
    throw InvalidArgument(
        "Matrix dimensions are incompatible for multiplication");
  }

  S21Matrix result(rows_, other.cols_);
  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < other.cols_; j++) {
      double sum = 0.0;
      for (int k = 0; k < cols_; k++) {
        sum += matrix_[i][k] * other.matrix_[k][j];
      }
      result.matrix_[i][j] = sum;
    }
  }
  Swap(result);
}

S21Matrix S21Matrix::Transpose() const {
  if (matrix_ == nullptr) {
    throw LogicError("Matrix memory is not allocated");
  }

  if (rows_ <= 0 || cols_ <= 0) {
    throw InvalidArgument("Matrix dimensions must be positive");
  }

  S21Matrix result(cols_, rows_);
  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      result.matrix_[j][i] = matrix_[i][j];
    }
  }
  return result;
}

double S21Matrix::Determinant() const {
  if (rows_ != cols_) {
    throw OutOfRange("Matrix must be square to compute the determinant");
  }
  if (matrix_ == nullptr) {
    throw LogicError("Matrix memory is not allocated");
  }

  if (rows_ <= 0 || cols_ <= 0) {
    throw InvalidArgument("Matrix dimensions must be positive");
  }

  double determinant = 0.0;
  if (rows_ == 1) {
    determinant = matrix_[0][0];
  } else if (rows_ == 2) {
    determinant = matrix_[0][0] * matrix_[1][1] - matrix_[0][1] * matrix_[1][0];
  } else {
    for (int i = 0; i < cols_; i++) {
      if (fabs(matrix_[0][i]) > EPSILON) {
        double minor_determinant = MinorMatrix(0, i).Determinant();
        determinant +=
            ((i % 2 == 0) ? 1 : -1) * matrix_[0][i] * minor_determinant;
      }
    }
  }
  return determinant;
}

S21Matrix S21Matrix::CalcComplements() const {
  if (rows_ != cols_) {
    throw OutOfRange("Matrix must be square to compute complements");
  }

  if (matrix_ == nullptr) {
    throw LogicError("Matrix memory is not allocated");
  }

  if (rows_ <= 0 || cols_ <= 0) {
    throw InvalidArgument("Matrix dimensions must be positive");
  }

  S21Matrix result(rows_, cols_);
  if (rows_ == 1) {
    result.matrix_[0][0] = 1.0;
  } else {
    for (int i = 0; i < rows_; i++) {
      for (int j = 0; j < cols_; j++) {
        S21Matrix minor_matrix = MinorMatrix(i, j);
        double sign = ((i + j) % 2 == 0) ? 1.0 : -1.0;
        result.matrix_[i][j] = sign * minor_matrix.Determinant();
      }
    }
  }
  return result;
}

S21Matrix S21Matrix::InverseMatrix() const {
  if (rows_ != cols_) {
    throw OutOfRange("Matrix must be square to compute inverse");
  }

  if (matrix_ == nullptr) {
    throw LogicError("Matrix memory is not allocated");
  }

  if (rows_ <= 0 || cols_ <= 0) {
    throw InvalidArgument("Matrix dimensions must be positive");
  }

  double determinant = Determinant();
  if (fabs(determinant) < EPSILON) {
    throw OutOfRange("Determinant is 0, matrix is not invertible");
  }

  S21Matrix complements_transposed = CalcComplements().Transpose();
  complements_transposed.MulNumber(1.0 / determinant);
  return complements_transposed;
}

S21Matrix S21Matrix::MinorMatrix(int row, int col) const {
  if (row < 0 || row >= rows_ || col < 0 || col >= cols_) {
    throw InvalidArgument("Minor matrix index out of range");
  }

  if (matrix_ == nullptr) {
    throw LogicError("Matrix memory is not allocated");
  }

  if (rows_ <= 0 || cols_ <= 0) {
    throw InvalidArgument("Matrix dimensions must be positive");
  }

  S21Matrix minor(rows_ - 1, cols_ - 1);
  for (int i = 0, minor_i = 0; i < rows_; i++) {
    if (i == row) continue;
    int minor_j = 0;
    for (int j = 0; j < cols_; j++) {
      if (j == col) continue;
      minor.matrix_[minor_i][minor_j] = matrix_[i][j];
      minor_j++;
    }
    minor_i++;
  }
  return minor;
}

// Операторы
S21Matrix &S21Matrix::operator=(const S21Matrix &other) {
  if (this != &other) {
    S21Matrix temp(other);
    Swap(temp);
  }
  return *this;
}

S21Matrix &S21Matrix::operator=(S21Matrix &&other) {
  if (this != &other) {
    FreeMemory();

    rows_ = other.rows_;
    cols_ = other.cols_;
    matrix_ = other.matrix_;

    other.rows_ = 0;
    other.cols_ = 0;
    other.matrix_ = nullptr;
  }
  return *this;
}

bool S21Matrix::operator==(const S21Matrix &other) const {
  return EqMatrix(other);
}

S21Matrix S21Matrix::operator+(const S21Matrix &other) const {
  S21Matrix result(*this);
  result.SumMatrix(other);
  return result;
}

S21Matrix S21Matrix::operator-(const S21Matrix &other) const {
  S21Matrix result(*this);
  result.SubMatrix(other);
  return result;
}

S21Matrix S21Matrix::operator*(const S21Matrix &other) const {
  S21Matrix result(*this);
  result.MulMatrix(other);
  return result;
}

S21Matrix S21Matrix::operator*(const double number) const {
  S21Matrix result(*this);
  result.MulNumber(number);
  return result;
}

S21Matrix &S21Matrix::operator+=(const S21Matrix &other) {
  SumMatrix(other);
  return *this;
}

S21Matrix &S21Matrix::operator-=(const S21Matrix &other) {
  SubMatrix(other);
  return *this;
}

S21Matrix &S21Matrix::operator*=(const S21Matrix &other) {
  MulMatrix(other);
  return *this;
}

S21Matrix &S21Matrix::operator*=(const double number) {
  MulNumber(number);
  return *this;
}
