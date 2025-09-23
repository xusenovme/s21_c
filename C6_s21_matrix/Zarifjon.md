## Peer review savoli: Nega calloc ishlatding?
**Javob: Chunki u avtomatik 0 bilan to‘ldiradi, qo‘shimcha memset shart emas, bu xavfsizroq.**

- s21_remove_matrix     
**Vazifasi: Matritsani tozalash va xotirani bo‘shatish.**

Nega kerak:                              **Xotira oqishini (memory leak) oldini olish.**

**Qo‘shimcha: matrixni NULL va o‘lchamlarni 0 qilib qo‘yadi.**

3. s21_is_bad_matrix
Vazifasi: Matritsa noto‘g‘ri bo‘lsa (NULL, o‘lchami <= 0) aniqlash.

4. s21_is_bad_eq_matrix
Vazifasi: Ikki matritsa o‘lchamlarini taqqoslash

Natija:

1 — biri noto‘g‘ri matritsa

2 — o‘lcham mos emas

0 — hammasi joyida

5. simpleArithmetics
Vazifasi: Qo‘shish va ayirish uchun umumiy kod.

znak = 1 → qo‘shish

znak = -1 → ayirish

6. s21_sum_matrix & s21_sub_matrix
Shunchaki simpleArithmetics ni chaqiradi.

7. s21_mult_number
Har bir elementni number ga ko‘paytiradi.

Matritsa nusxasini yaratib, qiymatlarni yozadi.

8. s21_mult_matrix
Shart: A->columns == B->rows

Har bir (i, j) element uchun:

𝑟
𝑒
𝑠
𝑢
𝑙
𝑡
[
𝑖
]
[
𝑗
]
=
∑
𝑘
=
0
𝐴
−
>
𝑐
𝑜
𝑙
𝑢
𝑚
𝑛
𝑠
−
1
𝐴
[
𝑖
]
[
𝑘
]
×
𝐵
[
𝑘
]
[
𝑗
]
result[i][j]= 
k=0
∑
A−>columns−1
​
 A[i][k]×B[k][j]
9. s21_transpose
(i, j) elementlarni (j, i) joyiga o‘tkazadi.

10. calcMinor (yordamchi)
Asosiy matritsadan bitta qator va ustunni olib tashlab, kichik matritsa (minor) tuzadi.

11. calcDeterminant (rekursiv)
Asosiy formula (Laplace expansion):

𝑑
𝑒
𝑡
(
𝐴
)
=
∑
𝑖
=
0
𝑛
−
1
(
−
1
)
𝑖
⋅
𝐴
[
0
]
[
𝑖
]
⋅
𝑑
𝑒
𝑡
(
𝑀
0
,
𝑖
)
det(A)= 
i=0
∑
n−1
​
 (−1) 
i
 ⋅A[0][i]⋅det(M 
0,i
​
 )
bu yerda 
𝑀
0
,
𝑖
M 
0,i
​
  — minor matritsa.

Har chaqiriqda kichikroq matritsa uchun determinant hisoblanadi.

12. s21_determinant
Kvadrat matritsa ekanligini tekshiradi

calcDeterminant chaqiradi

13. s21_calc_complements
Har bir element uchun minor det’ini hisoblaydi

Checkerboard (-1)^(i+j) bilan ishorani almashtiradi

14. s21_inverse_matrix
Kvadrat va det ≠ 0 ekanligini tekshiradi

Formulaga asoslanadi:

𝐴
−
1
=
1
det
⁡
(
𝐴
)
⋅
(
complements
)
𝑇
A 
−1
 = 
det(A)
1
​
 ⋅(complements) 
T
 
Bu yerda:

Algebraik to‘ldirish matritsasi (complements)

Transpoz (transpose)

1/det ga ko‘paytirish

15. s21_eq_matrix
O‘lcham teng va har bir element farqi ≤ 1e-7 bo‘lsa, teng deb hisoblaydi.

