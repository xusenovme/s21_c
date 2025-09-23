#include <check.h>
#include <stdlib.h>

#include "../s21_matrix.h"

// ------- CREATE MATRIX TESTS -------
START_TEST(test_create_matrix_valid) {
  matrix_t m;
  ck_assert_int_eq(s21_create_matrix(3, 3, &m), OK);
  ck_assert_ptr_nonnull(m.matrix);
  s21_remove_matrix(&m);
}
END_TEST

START_TEST(test_create_matrix_invalid) {
  matrix_t m;
  ck_assert_int_eq(s21_create_matrix(0, 3, &m), INCORRECT_MATRIX);
  ck_assert_int_eq(s21_create_matrix(3, 0, &m), INCORRECT_MATRIX);
  ck_assert_int_eq(s21_create_matrix(-1, -1, &m), INCORRECT_MATRIX);
  ck_assert_int_eq(s21_create_matrix(3, 3, NULL), INCORRECT_MATRIX);
}
END_TEST

// ------- EQUAL MATRIX TESTS -------
START_TEST(test_eq_matrix_true) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  A.matrix[0][0] = 1;
  B.matrix[0][0] = 1;
  ck_assert_int_eq(s21_eq_matrix(&A, &B), SUCCESS);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_false) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  A.matrix[0][0] = 1;
  B.matrix[0][0] = 2;
  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_null) {
  ck_assert_int_eq(s21_eq_matrix(NULL, NULL), FAILURE);
}
END_TEST

// ------- SUM & SUB MATRIX -------
START_TEST(test_sum_matrix) {
  matrix_t A, B, R;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  A.matrix[0][0] = 1;
  B.matrix[0][0] = 2;
  ck_assert_int_eq(s21_sum_matrix(&A, &B, &R), OK);
  ck_assert_double_eq(R.matrix[0][0], 3);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_sum_matrix_incorrect) {
  ck_assert_int_eq(s21_sum_matrix(NULL, NULL, NULL), INCORRECT_MATRIX);
}
END_TEST

START_TEST(test_sub_matrix) {
  matrix_t A, B, R;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  A.matrix[0][0] = 5;
  B.matrix[0][0] = 2;
  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), OK);
  ck_assert_double_eq(R.matrix[0][0], 3);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

// ------- MULT NUMBER -------
START_TEST(test_mult_number) {
  matrix_t A, R;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 2;
  ck_assert_int_eq(s21_mult_number(&A, 3, &R), OK);
  ck_assert_double_eq(R.matrix[0][0], 6);
  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_mult_number_null) {
  ck_assert_int_eq(s21_mult_number(NULL, 2, NULL), INCORRECT_MATRIX);
}
END_TEST

// ------- MULT MATRIX -------
START_TEST(test_mult_matrix_valid) {
  matrix_t A, B, R;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(3, 2, &B);
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &R), OK);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_mult_matrix_wrong_size) {
  matrix_t A, B, R;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(3, 3, &B);
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &R), CALCULATION_ERROR);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// ------- TRANSPOSE -------
START_TEST(test_transpose) {
  matrix_t A, R;
  s21_create_matrix(2, 3, &A);
  A.matrix[0][1] = 7;
  ck_assert_int_eq(s21_transpose(&A, &R), OK);
  ck_assert_double_eq(R.matrix[1][0], 7);
  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_transpose_null) {
  ck_assert_int_eq(s21_transpose(NULL, NULL), INCORRECT_MATRIX);
}
END_TEST

START_TEST(test_transpose_1x1) {
  matrix_t A, R;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 42;
  s21_transpose(&A, &R);
  ck_assert_double_eq(R.matrix[0][0], 42);
  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

// ------- DETERMINANT -------
START_TEST(test_determinant_2x2) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;
  double det = 0;
  ck_assert_int_eq(s21_determinant(&A, &det), OK);
  ck_assert_double_eq(det, -2);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_not_square) {
  matrix_t A;
  s21_create_matrix(2, 3, &A);
  double det = 0;
  ck_assert_int_eq(s21_determinant(&A, &det), CALCULATION_ERROR);
  s21_remove_matrix(&A);
}
END_TEST

// ------- INVERSE MATRIX -------
START_TEST(test_inverse_2x2) {
  matrix_t A, R;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 4;
  A.matrix[0][1] = 7;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 6;
  ck_assert_int_eq(s21_inverse_matrix(&A, &R), OK);
  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_inverse_singular) {
  matrix_t A, R;
  s21_create_matrix(2, 2, &A);
  // determinant = 0
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 4;
  ck_assert_int_eq(s21_inverse_matrix(&A, &R), CALCULATION_ERROR);
  s21_remove_matrix(&A);
}
END_TEST

// ------- SUITE -------
Suite *matrix_suite(void) {
  Suite *s = suite_create("Matrix");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_create_matrix_valid);
  tcase_add_test(tc, test_create_matrix_invalid);
  tcase_add_test(tc, test_eq_matrix_true);
  tcase_add_test(tc, test_eq_matrix_false);
  tcase_add_test(tc, test_eq_matrix_null);
  tcase_add_test(tc, test_sum_matrix);
  tcase_add_test(tc, test_sum_matrix_incorrect);
  tcase_add_test(tc, test_sub_matrix);
  tcase_add_test(tc, test_mult_number);
  tcase_add_test(tc, test_mult_number_null);
  tcase_add_test(tc, test_mult_matrix_valid);
  tcase_add_test(tc, test_mult_matrix_wrong_size);
  tcase_add_test(tc, test_transpose);
  tcase_add_test(tc, test_transpose_null);
  tcase_add_test(tc, test_transpose_1x1);
  tcase_add_test(tc, test_determinant_2x2);
  tcase_add_test(tc, test_determinant_not_square);
  tcase_add_test(tc, test_inverse_2x2);
  tcase_add_test(tc, test_inverse_singular);

  suite_add_tcase(s, tc);
  return s;
}

int main(void) {
  Suite *s = matrix_suite();
  SRunner *sr = srunner_create(s);
  srunner_run_all(sr, CK_NORMAL);
  int number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
