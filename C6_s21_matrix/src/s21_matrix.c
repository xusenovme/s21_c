#include "s21_matrix.h"

#include <math.h>
#include <stdlib.h>

void calcMinor(double **A, double **aux, int skipRow, int skipCol, int size) {
  for (int row = 0, x = 0; row < size; row++) {
    if (row == skipRow) continue;
    for (int col = 0, y = 0; col < size; col++) {
      if (col == skipCol) continue;
      aux[x][y++] = A[row][col];
    }
    x++;
  }
}

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  if (rows <= 0 || columns <= 0 || result == NULL) return INCORRECT_MATRIX;

  result->rows = rows;
  result->columns = columns;
  result->matrix = (double **)calloc(rows, sizeof(double *));
  if (!result->matrix) return ALLOC_FAIL;

  for (int i = 0; i < rows; ++i) {
    result->matrix[i] = (double *)calloc(columns, sizeof(double));
    if (!result->matrix[i]) {
      for (int j = 0; j < i; ++j) free(result->matrix[j]);
      free(result->matrix);
      return ALLOC_FAIL;
    }
  }

  return OK;
}

void s21_remove_matrix(matrix_t *A) {
  if (A && A->matrix) {
    for (int i = 0; i < A->rows; ++i) free(A->matrix[i]);
    free(A->matrix);
    A->matrix = NULL;
    A->rows = 0;
    A->columns = 0;
  }
}

int s21_is_bad_matrix(matrix_t *A) {
  return (A == NULL || A->matrix == NULL || A->rows <= 0 || A->columns <= 0);
}

int s21_is_bad_eq_matrix(matrix_t *A, matrix_t *B) {
  if (s21_is_bad_matrix(A) || s21_is_bad_matrix(B)) return 1;
  return (A->rows == B->rows && A->columns == B->columns) ? 0 : 2;
}

int simpleArithmetics(matrix_t *A, matrix_t *B, matrix_t *result, int znak) {
  int status = s21_is_bad_eq_matrix(A, B);
  if (status != 0) return status;

  status = s21_create_matrix(A->rows, A->columns, result);
  if (status != OK) return status;

  for (int i = 0; i < A->rows; ++i) {
    for (int j = 0; j < A->columns; ++j) {
      result->matrix[i][j] = A->matrix[i][j] + (znak * B->matrix[i][j]);
    }
  }

  return OK;
}

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  return simpleArithmetics(A, B, result, 1);
}

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  return simpleArithmetics(A, B, result, -1);
}

int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  int status = s21_is_bad_matrix(A);
  if (status != 0) return INCORRECT_MATRIX;

  status = s21_create_matrix(A->rows, A->columns, result);
  if (status != OK) return status;

  for (int i = 0; i < A->rows; ++i) {
    for (int j = 0; j < A->columns; ++j) {
      result->matrix[i][j] = A->matrix[i][j] * number;
    }
  }

  return OK;
}

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (s21_is_bad_matrix(A) || s21_is_bad_matrix(B)) return INCORRECT_MATRIX;
  if (A->columns != B->rows) return CALCULATION_ERROR;

  int status = s21_create_matrix(A->rows, B->columns, result);
  if (status != OK) return status;

  for (int i = 0; i < A->rows; ++i) {
    for (int j = 0; j < B->columns; ++j) {
      for (int k = 0; k < A->columns; ++k) {
        result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
      }
    }
  }

  return OK;
}

int s21_transpose(matrix_t *A, matrix_t *result) {
  if (s21_is_bad_matrix(A)) return INCORRECT_MATRIX;

  int status = s21_create_matrix(A->columns, A->rows, result);
  if (status != OK) return status;

  for (int i = 0; i < A->rows; ++i) {
    for (int j = 0; j < A->columns; ++j) {
      result->matrix[j][i] = A->matrix[i][j];
    }
  }

  return OK;
}

double calcDeterminant(matrix_t *A, int size) {
  if (size == 1) return A->matrix[0][0];

  matrix_t aux;
  s21_create_matrix(size - 1, size - 1, &aux);
  double result = 0.0;

  for (int i = 0; i < size; ++i) {
    calcMinor(A->matrix, aux.matrix, 0, i, size);
    double det = calcDeterminant(&aux, size - 1);
    result += ((i % 2 == 0 ? 1 : -1) * A->matrix[0][i] * det);
  }

  s21_remove_matrix(&aux);
  return result;
}

int s21_determinant(matrix_t *A, double *result) {
  if (s21_is_bad_matrix(A)) return INCORRECT_MATRIX;
  if (A->rows != A->columns) return CALCULATION_ERROR;

  *result = calcDeterminant(A, A->rows);
  return OK;
}

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  if (s21_is_bad_matrix(A)) return INCORRECT_MATRIX;
  if (A->rows != A->columns) return CALCULATION_ERROR;

  int status = s21_create_matrix(A->rows, A->columns, result);
  if (status != OK) return status;

  if (A->rows == 1) {
    result->matrix[0][0] = 1.0;
    return OK;
  }

  matrix_t minor;
  s21_create_matrix(A->rows - 1, A->columns - 1, &minor);

  for (int i = 0; i < A->rows; ++i) {
    for (int j = 0; j < A->columns; ++j) {
      calcMinor(A->matrix, minor.matrix, i, j, A->rows);
      double det = calcDeterminant(&minor, A->rows - 1);
      result->matrix[i][j] = ((i + j) % 2 == 0 ? 1 : -1) * det;
    }
  }

  s21_remove_matrix(&minor);
  return OK;
}

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  if (s21_is_bad_matrix(A)) return INCORRECT_MATRIX;
  if (A->rows != A->columns) return CALCULATION_ERROR;

  double det;
  if (s21_determinant(A, &det) != OK || fabs(det) < 1e-7)
    return CALCULATION_ERROR;

  matrix_t complements, transposed;
  s21_calc_complements(A, &complements);
  s21_transpose(&complements, &transposed);
  s21_mult_number(&transposed, 1.0 / det, result);

  s21_remove_matrix(&complements);
  s21_remove_matrix(&transposed);
  return OK;
}

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  if (s21_is_bad_eq_matrix(A, B) != 0) return FAILURE;

  for (int i = 0; i < A->rows; ++i) {
    for (int j = 0; j < A->columns; ++j) {
      if (fabs(A->matrix[i][j] - B->matrix[i][j]) > 1e-7) return FAILURE;
    }
  }

  return SUCCESS;
}
