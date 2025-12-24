#include "s21_matrix_oop.h"

#include <gtest/gtest.h>

TEST(ConstructorTests, DefaultConstructor) {
  S21Matrix A;
  EXPECT_EQ(A.GetRows(), S21Matrix::NUMBER);
  EXPECT_EQ(A.GetCols(), S21Matrix::NUMBER);
}

TEST(ConstructorTests, MoveConstructor) {
  S21Matrix A(2, 2);
  S21Matrix B(std::move(A));
  EXPECT_EQ(B.GetRows(), 2);
  EXPECT_EQ(B.GetCols(), 2);
  EXPECT_EQ(A.GetRows(), 0);
}

TEST(ConstructorTests, CopyConstructorBasic) {
  S21Matrix a(2, 2);
  a(0, 0) = 6;
  a(0, 1) = 3;
  a(1, 0) = 2;
  a(1, 1) = 1;
  S21Matrix b(a);
  ASSERT_TRUE(b == a);
}

TEST(ConstructorTests, CopyConstructorAfterMult) {
  S21Matrix a(2, 2);
  a(0, 0) = 2;
  a(0, 1) = 1;
  a(1, 0) = 0;
  a(1, 1) = -1;
  a *= a;
  S21Matrix b(a);
  ASSERT_TRUE(b == a);
}

TEST(ConstructorTests, CopyConstructorWithAssignment) {
  S21Matrix a(2, 2);
  a(0, 0) = 3;
  a(0, 1) = 2;
  a(1, 0) = 1;
  a(1, 1) = 0;
  a = a * a;
  S21Matrix b(a);
  ASSERT_TRUE(b == a);
}

TEST(ResizeTests, SetRowsUp) {
  S21Matrix A(3, 3);
  A.SetRows(5);
  EXPECT_EQ(A.GetRows(), 5);
}

TEST(ResizeTests, SetColsUp) {
  S21Matrix A(3, 3);
  A.SetCols(6);
  EXPECT_EQ(A.GetCols(), 6);
}

TEST(AccessorTests, GetRowsBasic) {
  S21Matrix A(4, 3);
  EXPECT_EQ(A.GetRows(), 4);
}

TEST(ConstructorTests, CustomConstructor_3x5) {
  S21Matrix A(3, 5);
  EXPECT_EQ(A.GetRows(), 3);
  EXPECT_EQ(A.GetCols(), 5);
}

TEST(EqualityTests, EqualEmptyMatrices) {
  S21Matrix A(4, 4);
  S21Matrix D(4, 4);
  ASSERT_TRUE(A == D);
}

TEST(EqualityTests, UnequalDifferentSize) {
  S21Matrix A(3, 3);
  S21Matrix B(2, 2);
  ASSERT_FALSE(A == B);
}

TEST(OperatorTests, MultiplyByNegativeNumber) {
  S21Matrix a(2, 2), b(2, 2);
  a(0, 0) = 4;
  a(0, 1) = 3;
  a(1, 0) = 2;
  a(1, 1) = 1;
  b(0, 0) = -4;
  b(0, 1) = -3;
  b(1, 0) = -2;
  b(1, 1) = -1;
  S21Matrix c = b * -1;
  ASSERT_TRUE(c == a);
}

TEST(OperatorTests, AddMatrix) {
  S21Matrix a(2, 2), b(2, 2), c(2, 2);
  for (int i = 0; i < 2; ++i)
    for (int j = 0; j < 2; ++j) {
      a(i, j) = i + j;
      b(i, j) = (i + j) * 2;
      c(i, j) = a(i, j) + b(i, j);
    }
  ASSERT_TRUE(a + b == c);
}

TEST(AccessorTests, GetColsBasic) {
  S21Matrix a(3, 4);
  EXPECT_EQ(a.GetCols(), 4);
}

TEST(ResizeTests, SetRowsDown) {
  S21Matrix a(4, 3);
  a.SetRows(2);
  EXPECT_EQ(a.GetRows(), 2);
  EXPECT_FALSE(a.GetRows() == 4);
}

TEST(OperatorTests, AssignmentOperator) {
  S21Matrix a(2, 2), b(3, 3);
  a = b;
  EXPECT_TRUE(a == b);
}

TEST(EqualityTests, EqualSameSizeDefault) {
  S21Matrix a(2, 2), b(2, 2);
  ASSERT_TRUE(a == b);
}

TEST(EqualityTests, NotEqualDifferentSizes) {
  S21Matrix a(3, 3), b(4, 4);
  EXPECT_FALSE(a == b);
}

TEST(OperatorTests, MatrixSubtraction) {
  S21Matrix a(2, 2), b(2, 2), c(2, 2);
  a(0, 0) = 9;
  a(0, 1) = 6;
  a(1, 0) = 3;
  a(1, 1) = 0;
  b(0, 0) = 1;
  b(0, 1) = 2;
  b(1, 0) = 3;
  b(1, 1) = 4;
  c(0, 0) = 8;
  c(0, 1) = 4;
  c(1, 0) = 0;
  c(1, 1) = -4;
  ASSERT_TRUE(a - b == c);
}

TEST(OperatorTests, AddEqualOperator) {
  S21Matrix a(2, 2), b(2, 2), c(2, 2);
  a(0, 0) = 1;
  a(0, 1) = 2;
  a(1, 0) = 3;
  a(1, 1) = 4;
  b(0, 0) = 5;
  b(0, 1) = 6;
  b(1, 0) = 7;
  b(1, 1) = 8;
  c(0, 0) = 6;
  c(0, 1) = 8;
  c(1, 0) = 10;
  c(1, 1) = 12;
  a += b;
  ASSERT_TRUE(a == c);
}

TEST(OperatorTests, SubEqualOperator) {
  S21Matrix a(2, 2), b(2, 2), c(2, 2);
  a(0, 0) = 7.1;
  a(0, 1) = 6.2;
  a(1, 0) = 5.3;
  a(1, 1) = 4.4;
  b(0, 0) = 1.1;
  b(0, 1) = 2.2;
  b(1, 0) = 3.3;
  b(1, 1) = 4.4;
  c(0, 0) = 6.0;
  c(0, 1) = 4.0;
  c(1, 0) = 2.0;
  c(1, 1) = 0.0;
  a -= b;
  ASSERT_TRUE(a == c);
}

TEST(OperatorTests, MultiplyByNumber) {
  S21Matrix a(3, 3), b(3, 3);
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j) {
      a(i, j) = 1;
      b(i, j) = 1 * 2.5;
    }
  S21Matrix c = a * 2.5;
  ASSERT_TRUE(c == b);
}

TEST(OperatorTests, MultiplyByNumberEqual) {
  S21Matrix a(3, 3), b(3, 3);
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j) {
      a(i, j) = 3;
      b(i, j) = 3 * 1.1;
    }
  a *= 1.1;
  ASSERT_TRUE(a == b);
}

TEST(OperatorTests, IndexAccess) {
  S21Matrix a(10, 10);
  a(7, 7) = 77;
  ASSERT_EQ(a(7, 7), 77);
}

TEST(OperatorTests, MultiplyByZero) {
  S21Matrix a(2, 2);
  a(0, 0) = 4;
  a(0, 1) = 3;
  a(1, 0) = 2;
  a(1, 1) = 1;

  S21Matrix b = a * 0;
  EXPECT_EQ(b(0, 0), 0);
  EXPECT_EQ(b(0, 1), 0);
  EXPECT_EQ(b(1, 0), 0);
  EXPECT_EQ(b(1, 1), 0);

  a *= 0;
  EXPECT_TRUE(a == b);
}

TEST(OperatorTests, ChainOperations) {
  S21Matrix a(2, 2);
  a(0, 0) = 1;
  a(0, 1) = 2;
  a(1, 0) = 3;
  a(1, 1) = 4;

  S21Matrix b = a;
  S21Matrix c = a + a - a * 1;

  EXPECT_TRUE(b == c);
}

TEST(OperatorTests, FriendMultiplicationOperator) {
  S21Matrix A(2, 2);
  A(0, 0) = 1;
  A(0, 1) = 2;
  A(1, 0) = 3;
  A(1, 1) = 4;

  // Проверка обычного умножения
  S21Matrix B = A * 2.5;
  EXPECT_NEAR(B(0, 0), 2.5, S21Matrix::EPSILON);
  EXPECT_NEAR(B(0, 1), 5.0, S21Matrix::EPSILON);
  EXPECT_NEAR(B(1, 0), 7.5, S21Matrix::EPSILON);
  EXPECT_NEAR(B(1, 1), 10.0, S21Matrix::EPSILON);

  // Проверка friend оператора (число * матрица)
  S21Matrix C = 2.5 * A;
  EXPECT_NEAR(C(0, 0), 2.5, S21Matrix::EPSILON);
  EXPECT_NEAR(C(0, 1), 5.0, S21Matrix::EPSILON);
  EXPECT_NEAR(C(1, 0), 7.5, S21Matrix::EPSILON);
  EXPECT_NEAR(C(1, 1), 10.0, S21Matrix::EPSILON);

  // Проверка коммутативности
  EXPECT_TRUE(B.EqMatrix(C));
}

TEST(Operations, SumMatrixSimple) {
  S21Matrix a(2, 2), b(2, 2), c(2, 2);
  a(0, 0) = 1;
  a(0, 1) = 2;
  a(1, 0) = 3;
  a(1, 1) = 4;
  b(0, 0) = 5;
  b(0, 1) = 6;
  b(1, 0) = 7;
  b(1, 1) = 8;
  c(0, 0) = 6;
  c(0, 1) = 8;
  c(1, 0) = 10;
  c(1, 1) = 12;
  a.SumMatrix(b);
  ASSERT_TRUE(a == c);
}

TEST(Operations, SubMatrixSimple) {
  S21Matrix a(2, 2), b(2, 2), c(2, 2);
  a(0, 0) = 9;
  a(0, 1) = 8;
  a(1, 0) = 7;
  a(1, 1) = 6;
  b(0, 0) = 1;
  b(0, 1) = 2;
  b(1, 0) = 3;
  b(1, 1) = 4;
  c(0, 0) = 8;
  c(0, 1) = 6;
  c(1, 0) = 4;
  c(1, 1) = 2;
  a.SubMatrix(b);
  ASSERT_TRUE(a == c);
}

TEST(Operations, MulByNumberSimple) {
  S21Matrix a(2, 2), b(2, 2);
  a(0, 0) = 1;
  a(0, 1) = 2;
  a(1, 0) = 3;
  a(1, 1) = 4;
  b(0, 0) = 2;
  b(0, 1) = 4;
  b(1, 0) = 6;
  b(1, 1) = 8;
  a.MulNumber(2);
  ASSERT_TRUE(a == b);
}

TEST(Inverse, InvertSimpleMatrix) {
  S21Matrix result(3, 3);
  result(0, 0) = 0;
  result(0, 1) = 1;
  result(0, 2) = -0.75;
  result(1, 0) = -0.5;
  result(1, 1) = 3;
  result(1, 2) = -2;
  result(2, 0) = 0.5;
  result(2, 1) = -3.5;
  result(2, 2) = 2.5;

  S21Matrix R(3, 3);
  R(0, 0) = 8;
  R(0, 1) = 2;
  R(0, 2) = 4;
  R(1, 0) = 4;
  R(1, 1) = 6;
  R(1, 2) = 6;
  R(2, 0) = 4;
  R(2, 1) = 8;
  R(2, 2) = 8;

  S21Matrix result_inverse = R.InverseMatrix();
  EXPECT_TRUE(result == result_inverse);
}

TEST(ExceptionTests, CheckMatrixSizeMismatch) {
  S21Matrix A(2, 2);
  S21Matrix B(3, 3);

  EXPECT_THROW(A.CheckMatrix(B), S21Matrix::InvalidArgument);
}

TEST(ExceptionTests, InvalidConstructorArguments) {
  EXPECT_THROW(S21Matrix A(-1, 5), S21Matrix::InvalidArgument);
  EXPECT_THROW(S21Matrix A(3, -2), S21Matrix::InvalidArgument);
  EXPECT_THROW(S21Matrix A(0, 5), S21Matrix::InvalidArgument);
  EXPECT_THROW(S21Matrix A(5, 0), S21Matrix::InvalidArgument);
}

TEST(ExceptionTests, IndexOutOfRange) {
  S21Matrix A(3, 3);
  EXPECT_THROW(A(5, 2), S21Matrix::InvalidArgument);
  EXPECT_THROW(A(2, 5), S21Matrix::InvalidArgument);
  EXPECT_THROW(A(-1, 2), S21Matrix::InvalidArgument);
  EXPECT_THROW(A(2, -1), S21Matrix::InvalidArgument);

  // Const версия
  const S21Matrix& constA = A;
  EXPECT_THROW(constA(5, 2), S21Matrix::InvalidArgument);
  EXPECT_THROW(constA(2, 5), S21Matrix::InvalidArgument);
  EXPECT_THROW(constA(-1, 2), S21Matrix::InvalidArgument);
  EXPECT_THROW(constA(2, -1), S21Matrix::InvalidArgument);
}

TEST(ExceptionTests, DeterminantNonSquareMatrix) {
  S21Matrix A(2, 3);
  EXPECT_THROW(A.Determinant(), S21Matrix::OutOfRange);

  S21Matrix B(3, 2);
  EXPECT_THROW(B.Determinant(), S21Matrix::OutOfRange);

  // Одномерная матрица
  S21Matrix C(1, 5);
  EXPECT_THROW(C.Determinant(), S21Matrix::OutOfRange);
}

TEST(ExceptionTests, CalcComplementsNonSquare) {
  S21Matrix A(2, 3);
  EXPECT_THROW(A.CalcComplements(), S21Matrix::OutOfRange);

  S21Matrix B(1, 1);
  EXPECT_NO_THROW(B.CalcComplements());
}

TEST(ExceptionTests, InverseNonSquareMatrix) {
  S21Matrix A(2, 3);
  EXPECT_THROW(A.InverseMatrix(), S21Matrix::OutOfRange);
}

TEST(ExceptionTests, InverseSingularMatrix) {
  S21Matrix A(2, 2);
  A(0, 0) = 1;
  A(0, 1) = 2;
  A(1, 0) = 2;
  A(1, 1) = 4;
  EXPECT_THROW(A.InverseMatrix(), S21Matrix::OutOfRange);

  S21Matrix B(1, 1);
  B(0, 0) = 0.0;
  EXPECT_THROW(B.InverseMatrix(), S21Matrix::OutOfRange);
}

TEST(ExceptionTests, MatrixOperationsMismatch) {
  S21Matrix A(2, 3);
  S21Matrix B(2, 2);

  EXPECT_THROW(A.SumMatrix(B), S21Matrix::InvalidArgument);
  EXPECT_THROW(A.SubMatrix(B), S21Matrix::InvalidArgument);
  EXPECT_THROW(A += B, S21Matrix::InvalidArgument);
  EXPECT_THROW(A -= B, S21Matrix::InvalidArgument);

  S21Matrix C(3, 2);
  S21Matrix D(3, 3);
  EXPECT_THROW(C.MulMatrix(D), S21Matrix::InvalidArgument);
  EXPECT_THROW(C *= D, S21Matrix::InvalidArgument);
}

TEST(ExceptionTests, EqMatrixInvalidMatrices) {
  S21Matrix A(2, 2);
  S21Matrix B;

  EXPECT_FALSE(A == B);

  S21Matrix C(std::move(A));
  EXPECT_FALSE(A == B);
}

TEST(ExceptionTests, TransposeNullptr) {
  S21Matrix A;
  S21Matrix B(std::move(A));
  EXPECT_THROW(A.Transpose(), S21Matrix::LogicError);
}

TEST(ExceptionTests, MulMatrixNullptr) {
  S21Matrix A(2, 2);
  S21Matrix B;
  S21Matrix C(std::move(B));

  EXPECT_THROW(A.MulMatrix(B), S21Matrix::LogicError);
  EXPECT_THROW(A *= B, S21Matrix::LogicError);
}

TEST(ExceptionTests, CheckMatrixInvalid) {
  S21Matrix A(2, 2);
  S21Matrix B(3, 3);

  // A и B разных размеров - должно бросить InvalidArgument
  EXPECT_THROW(A.CheckMatrix(B), S21Matrix::InvalidArgument);

  // Создаем матрицу C и перемещаем ее
  S21Matrix C;
  S21Matrix D(std::move(C));

  // C после move должна быть пустой (0x0 с nullptr)
  EXPECT_EQ(C.GetRows(), 0);
  EXPECT_EQ(C.GetCols(), 0);

  // Проверяем A.CheckMatrix(C) - C пустая, rows_=0, cols_=0
  // Это должно бросить InvalidArgument ("Matrix dimensions must be positive")
  EXPECT_THROW(A.CheckMatrix(C), S21Matrix::InvalidArgument);

  // Проверяем, что D имеет правильные размеры
  EXPECT_EQ(D.GetRows(), S21Matrix::NUMBER);
  EXPECT_EQ(D.GetCols(), S21Matrix::NUMBER);
}

TEST(ExceptionTests, MoveConstructorAndAssignment) {
  S21Matrix A(3, 3);
  A(0, 0) = 1;
  A(1, 1) = 2;
  A(2, 2) = 3;

  // Move конструктор
  S21Matrix B(std::move(A));
  EXPECT_EQ(B.GetRows(), 3);
  EXPECT_EQ(B.GetCols(), 3);
  EXPECT_EQ(B(0, 0), 1);
  EXPECT_EQ(B(1, 1), 2);
  EXPECT_EQ(B(2, 2), 3);
  EXPECT_EQ(A.GetRows(), 0);
  EXPECT_EQ(A.GetCols(), 0);

  // Move assignment
  S21Matrix C;
  C = std::move(B);

  EXPECT_EQ(C.GetRows(), 3);
  EXPECT_EQ(C.GetCols(), 3);
  EXPECT_EQ(C(0, 0), 1);
  EXPECT_EQ(C(1, 1), 2);
  EXPECT_EQ(C(2, 2), 3);
}

TEST(ExceptionTests, SelfAssignment) {
  S21Matrix A(2, 2);
  A(0, 0) = 5;
  A(1, 1) = 5;

  A = A;
  EXPECT_EQ(A.GetRows(), 2);
  EXPECT_EQ(A.GetCols(), 2);
  EXPECT_EQ(A(0, 0), 5);
  EXPECT_EQ(A(1, 1), 5);
}

TEST(ExceptionTests, DeterminantOfEmptyAfterMove) {
  S21Matrix A(2, 2);
  S21Matrix B(std::move(A));

  EXPECT_THROW(A.Determinant(), S21Matrix::LogicError);
}

TEST(ExceptionTests, MinorMatrixEdgeCases) {
  S21Matrix A(3, 3);
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A(i, j) = i * 3 + j + 1;
    }
  }

  EXPECT_NO_THROW(A.MinorMatrix(0, 0));
  EXPECT_NO_THROW(A.MinorMatrix(2, 2));

  EXPECT_THROW(A.MinorMatrix(-1, 0), S21Matrix::InvalidArgument);
  EXPECT_THROW(A.MinorMatrix(0, -1), S21Matrix::InvalidArgument);
  EXPECT_THROW(A.MinorMatrix(3, 0), S21Matrix::InvalidArgument);
  EXPECT_THROW(A.MinorMatrix(0, 3), S21Matrix::InvalidArgument);
}

TEST(ExceptionTests, CalcComplements1x1) {
  S21Matrix A(1, 1);
  A(0, 0) = 5.0;

  S21Matrix complements = A.CalcComplements();
  EXPECT_EQ(complements.GetRows(), 1);
  EXPECT_EQ(complements.GetCols(), 1);
  EXPECT_EQ(complements(0, 0), 1.0);
}

TEST(ExceptionTests, Inverse1x1) {
  S21Matrix A(1, 1);
  A(0, 0) = 5.0;

  S21Matrix inverse = A.InverseMatrix();
  EXPECT_EQ(inverse.GetRows(), 1);
  EXPECT_EQ(inverse.GetCols(), 1);
  EXPECT_NEAR(inverse(0, 0), 0.2, S21Matrix::EPSILON);

  S21Matrix B(1, 1);
  B(0, 0) = 0.0;
  EXPECT_THROW(B.InverseMatrix(), S21Matrix::OutOfRange);
}

TEST(ExceptionTests, SetRowsSetColsEdgeCases) {
  S21Matrix A(3, 3);
  A(0, 0) = 1;
  A.SetRows(3);
  A.SetCols(3);
  EXPECT_EQ(A.GetRows(), 3);
  EXPECT_EQ(A.GetCols(), 3);
  EXPECT_EQ(A(0, 0), 1);

  A.SetRows(2);
  A.SetCols(2);
  EXPECT_EQ(A.GetRows(), 2);
  EXPECT_EQ(A.GetCols(), 2);
  EXPECT_EQ(A(0, 0), 1);

  A.SetRows(4);
  A.SetCols(4);
  EXPECT_EQ(A.GetRows(), 4);
  EXPECT_EQ(A.GetCols(), 4);
  EXPECT_EQ(A(0, 0), 1);
  EXPECT_EQ(A(3, 3), 0);

  S21Matrix B(2, 2);
  EXPECT_NO_THROW(B.SetRows(1));
  EXPECT_NO_THROW(B.SetCols(1));

  // Изменяем ожидания - теперь должно выбрасываться исключение
  EXPECT_THROW(B.SetRows(0), S21Matrix::InvalidArgument);
  EXPECT_THROW(B.SetCols(-1), S21Matrix::InvalidArgument);
}

TEST(ExceptionTests, ExceptionMessages) {
  S21Matrix::InvalidArgument invArg("Custom invalid argument");
  EXPECT_STREQ(invArg.what(), "Custom invalid argument");

  S21Matrix::LogicError logicErr("Custom logic error");
  EXPECT_STREQ(logicErr.what(), "Custom logic error");

  S21Matrix::OutOfRange outRange("Custom out of range");
  EXPECT_STREQ(outRange.what(), "Custom out of range");

  S21Matrix::InvalidArgument invArgDefault;
  EXPECT_STREQ(invArgDefault.what(), "Invalid argument");

  S21Matrix::LogicError logicErrDefault;
  EXPECT_STREQ(logicErrDefault.what(), "Logic error");

  S21Matrix::OutOfRange outRangeDefault;
  EXPECT_STREQ(outRangeDefault.what(), "Out of range");
}

TEST(AccessorTests, ConstAccessors) {
  const S21Matrix A(3, 4);
  EXPECT_EQ(A.GetRows(), 3);
  EXPECT_EQ(A.GetCols(), 4);

  S21Matrix B(2, 2);
  B(0, 0) = 5.0;
  const S21Matrix& constB = B;
  EXPECT_EQ(constB(0, 0), 5.0);
}

TEST(ResizeTests, ResizePreservesData) {
  S21Matrix A(2, 2);
  A(0, 0) = 1;
  A(0, 1) = 2;
  A(1, 0) = 3;
  A(1, 1) = 4;

  A.SetRows(3);
  A.SetCols(3);

  EXPECT_EQ(A.GetRows(), 3);
  EXPECT_EQ(A.GetCols(), 3);
  EXPECT_EQ(A(0, 0), 1);
  EXPECT_EQ(A(0, 1), 2);
  EXPECT_EQ(A(1, 0), 3);
  EXPECT_EQ(A(1, 1), 4);
  EXPECT_EQ(A(0, 2), 0);
  EXPECT_EQ(A(2, 0), 0);
  EXPECT_EQ(A(2, 2), 0);

  A.SetRows(2);
  A.SetCols(2);
  EXPECT_EQ(A.GetRows(), 2);
  EXPECT_EQ(A.GetCols(), 2);
  EXPECT_EQ(A(0, 0), 1);
  EXPECT_EQ(A(0, 1), 2);
  EXPECT_EQ(A(1, 0), 3);
  EXPECT_EQ(A(1, 1), 4);
}

TEST(MatrixOperations, TransposeTest) {
  S21Matrix A(2, 3);
  A(0, 0) = 1;
  A(0, 1) = 2;
  A(0, 2) = 3;
  A(1, 0) = 4;
  A(1, 1) = 5;
  A(1, 2) = 6;

  S21Matrix B = A.Transpose();
  EXPECT_EQ(B.GetRows(), 3);
  EXPECT_EQ(B.GetCols(), 2);
  EXPECT_EQ(B(0, 0), 1);
  EXPECT_EQ(B(1, 0), 2);
  EXPECT_EQ(B(2, 0), 3);
  EXPECT_EQ(B(0, 1), 4);
  EXPECT_EQ(B(1, 1), 5);
  EXPECT_EQ(B(2, 1), 6);
}

TEST(MatrixOperations, DeterminantTest) {
  S21Matrix A(3, 3);
  A(0, 0) = 1;
  A(0, 1) = 2;
  A(0, 2) = 3;
  A(1, 0) = 4;
  A(1, 1) = 5;
  A(1, 2) = 6;
  A(2, 0) = 7;
  A(2, 1) = 8;
  A(2, 2) = 9;

  double det = A.Determinant();
  EXPECT_NEAR(det, 0.0, S21Matrix::EPSILON);

  S21Matrix B(2, 2);
  B(0, 0) = 1;
  B(0, 1) = 2;
  B(1, 0) = 3;
  B(1, 1) = 4;
  det = B.Determinant();
  EXPECT_NEAR(det, -2.0, S21Matrix::EPSILON);

  S21Matrix C(1, 1);
  C(0, 0) = 5;
  det = C.Determinant();
  EXPECT_NEAR(det, 5.0, S21Matrix::EPSILON);
}

TEST(MatrixOperations, CalcComplementsTest) {
  S21Matrix A(3, 3);
  A(0, 0) = 1;
  A(0, 1) = 2;
  A(0, 2) = 3;
  A(1, 0) = 0;
  A(1, 1) = 4;
  A(1, 2) = 2;
  A(2, 0) = 5;
  A(2, 1) = 2;
  A(2, 2) = 1;

  S21Matrix comps = A.CalcComplements();
  EXPECT_EQ(comps.GetRows(), 3);
  EXPECT_EQ(comps.GetCols(), 3);

  EXPECT_NEAR(comps(0, 0), 0.0, S21Matrix::EPSILON);
  EXPECT_NEAR(comps(0, 1), 10.0, S21Matrix::EPSILON);
  EXPECT_NEAR(comps(0, 2), -20.0, S21Matrix::EPSILON);
}

int main() {
  testing::InitGoogleTest();
  return RUN_ALL_TESTS();
}
