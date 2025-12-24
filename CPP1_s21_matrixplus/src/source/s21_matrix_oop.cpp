#include "s21_matrix_oop.h"

#include <algorithm>

void S21Matrix::Swap(S21Matrix &other) {
  std::swap(rows_, other.rows_);
  std::swap(cols_, other.cols_);
  std::swap(matrix_, other.matrix_);
}

void S21Matrix::FreeMemory() {
  if (matrix_ != nullptr) {
    for (int i = 0; i < rows_; i++) {
      delete[] matrix_[i];
    }
    delete[] matrix_;
  }
}

void S21Matrix::SetRows(int rows) {
  if (rows <= 0) {
    throw InvalidArgument("Rows must be positive");
  }

  if (rows != rows_) {
    S21Matrix result(rows, cols_);
    int min_rows = (rows < rows_) ? rows : rows_;
    for (int i = 0; i < min_rows; i++) {
      for (int j = 0; j < cols_; j++) {
        result.matrix_[i][j] = matrix_[i][j];
      }
    }

    // Освобождаем старую память перед заменой
    FreeMemory();
    rows_ = result.rows_;
    cols_ = result.cols_;
    matrix_ = result.matrix_;

    // Обнуляем result, чтобы не освобождать память в его деструкторе
    result.rows_ = 0;
    result.cols_ = 0;
    result.matrix_ = nullptr;
  }
}

void S21Matrix::SetCols(int cols) {
  if (cols <= 0) {
    throw InvalidArgument("Cols must be positive");
  }

  if (cols != cols_) {
    S21Matrix result(rows_, cols);
    int min_cols = (cols < cols_) ? cols : cols_;
    for (int i = 0; i < rows_; i++) {
      for (int j = 0; j < min_cols; j++) {
        result.matrix_[i][j] = matrix_[i][j];
      }
    }

    // Освобождаем старую память перед заменой
    FreeMemory();
    rows_ = result.rows_;
    cols_ = result.cols_;
    matrix_ = result.matrix_;

    // Обнуляем result
    result.rows_ = 0;
    result.cols_ = 0;
    result.matrix_ = nullptr;
  }
}

int S21Matrix::GetRows() const { return rows_; }
int S21Matrix::GetCols() const { return cols_; }

void S21Matrix::AllocateMemory() {
  matrix_ = new double *[rows_];
  for (int i = 0; i < rows_; i++) {
    matrix_[i] = new double[cols_]();
  }
}

S21Matrix::S21Matrix() : rows_(NUMBER), cols_(NUMBER), matrix_(nullptr) {
  AllocateMemory();
}

S21Matrix::S21Matrix(int rows, int cols)
    : rows_(rows), cols_(cols), matrix_(nullptr) {
  if (rows <= 0 || cols <= 0) {
    throw InvalidArgument("Invalid matrix size");
  }
  AllocateMemory();
}

S21Matrix::S21Matrix(const S21Matrix &other)
    : rows_(other.rows_), cols_(other.cols_), matrix_(nullptr) {
  AllocateMemory();
  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      matrix_[i][j] = other.matrix_[i][j];
    }
  }
}

S21Matrix::S21Matrix(S21Matrix &&other)
    : rows_(other.rows_), cols_(other.cols_), matrix_(other.matrix_) {
  other.rows_ = 0;
  other.cols_ = 0;
  other.matrix_ = nullptr;
}

S21Matrix::~S21Matrix() {
  FreeMemory();
  rows_ = 0;
  cols_ = 0;
  matrix_ = nullptr;
}

double &S21Matrix::operator()(int i, int j) {
  if (i >= rows_ || j >= cols_ || i < 0 || j < 0) {
    throw InvalidArgument("Index is out of range.");
  }
  return matrix_[i][j];
}

const double &S21Matrix::operator()(int i, int j) const {
  if (i >= rows_ || j >= cols_ || i < 0 || j < 0) {
    throw InvalidArgument("Index is out of range.");
  }
  return matrix_[i][j];
}
