// Lab_Code_07_01_rec

#include <iostream>
#include <iomanip>
#include <time.h>

using namespace std;

void Create(int** Z, const int rowCount, const int colCount, const int Low, const int High, int i = 0, int j = 0);
void Print(int** Z, const int rowCount, const int colCount, int i = 0, int j = 0);
bool NeedSwap(int** Z, const int col);
void Change(int** Z, const int col1, const int col2, const int rowCount, int i = 0);
void Sort(int** Z, const int rowCount, const int colCount, int i0 = 0, int i1 = 0);
bool Criterion(int** Z, const int i, const int j);
void Calc(int** Z, const int rowCount, const int colCount, int& S, int& k, int i = 0, int j = 0);

int main() {
	srand((unsigned)time(NULL));

	const int Low = 4;
	const int High = 45;
	const int rowCount = 9;
	const int colCount = 7;

	int** Z = new int* [rowCount];
	for (int i = 0; i < rowCount; i++)
		Z[i] = new int[colCount];

	Create(Z, rowCount, colCount, Low, High);
	cout << "Initial matrix:" << endl;
	Print(Z, rowCount, colCount);

	Sort(Z, rowCount, colCount);
	cout << "Sorted matrix:" << endl;
	Print(Z, rowCount, colCount);

	int S = 0;
	int k = 0;
	Calc(Z, rowCount, colCount, S, k);
	cout << "S = " << S << endl;
	cout << "k = " << k << endl;
	cout << "Matrix after replacement:" << endl;
	Print(Z, rowCount, colCount);

	for (int i = 0; i < rowCount; i++)
		delete[] Z[i];
	delete[] Z;
	return 0;
}

// рекурсивно заповнює матрицю випадковими числами з [Low; High]
// i, j – поточні індекси рядка і стовпчика
void Create(int** Z, const int rowCount, const int colCount, const int Low, const int High, int i, int j) {
	if (i >= rowCount)
		return;
	if (j >= colCount) {
		Create(Z, rowCount, colCount, Low, High, i + 1, 0);
		return;
	}
	Z[i][j] = Low + rand() % (High - Low + 1);
	Create(Z, rowCount, colCount, Low, High, i, j + 1);
}

// рекурсивно виводить матрицю у вигляді таблиці
// i, j – поточні індекси рядка і стовпчика
void Print(int** Z, const int rowCount, const int colCount, int i, int j) {
	if (i == 0 && j == 0)
		cout << endl;
	if (i >= rowCount) {
		cout << endl;
		return;
	}
	if (j >= colCount) {
		cout << endl;
		Print(Z, rowCount, colCount, i + 1, 0);
		return;
	}
	cout << setw(4) << Z[i][j];
	Print(Z, rowCount, colCount, i, j + 1);
}

// true, якщо стовпчики col і col+1 треба поміняти місцями:
// 1-й рядок – спадання, 2-й – зростання, 3-й – спадання
bool NeedSwap(int** Z, const int col) {
	if (Z[0][col] != Z[0][col + 1])
		return Z[0][col] < Z[0][col + 1];
	if (Z[1][col] != Z[1][col + 1])
		return Z[1][col] > Z[1][col + 1];
	return Z[2][col] < Z[2][col + 1];
}

// рекурсивно міняє місцями два стовпчики; i – поточний рядок
void Change(int** Z, const int col1, const int col2, const int rowCount, int i) {
	if (i >= rowCount)
		return;
	int tmp = Z[i][col1];
	Z[i][col1] = Z[i][col2];
	Z[i][col2] = tmp;
	Change(Z, col1, col2, rowCount, i + 1);
}

// рекурсивне сортування стовпчиків методом бульбашки
// i0 – номер проходу, i1 – позиція в поточному проході
void Sort(int** Z, const int rowCount, const int colCount, int i0, int i1) {
	if (i0 >= colCount - 1)
		return;
	if (i1 >= colCount - i0 - 1) {
		Sort(Z, rowCount, colCount, i0 + 1, 0);
		return;
	}
	if (NeedSwap(Z, i1))
		Change(Z, i1, i1 + 1, rowCount);
	Sort(Z, rowCount, colCount, i0, i1 + 1);
}

// критерій: елемент парний і обидва його індекси парні
bool Criterion(int** Z, const int i, const int j) {
	return Z[i][j] % 2 == 0 && i % 2 == 0 && j % 2 == 0;
}

// рекурсивно рахує кількість (k) і суму (S) елементів за критерієм та замінює їх нулями
// i, j – поточні індекси рядка і стовпчика
void Calc(int** Z, const int rowCount, const int colCount, int& S, int& k, int i, int j) {
	if (i == 0 && j == 0) {
		S = 0;
		k = 0;
	}
	if (i >= rowCount)
		return;
	if (j >= colCount) {
		Calc(Z, rowCount, colCount, S, k, i + 1, 0);
		return;
	}
	if (Criterion(Z, i, j)) {
		S += Z[i][j];
		k++;
		Z[i][j] = 0;
	}
	Calc(Z, rowCount, colCount, S, k, i, j + 1);
}