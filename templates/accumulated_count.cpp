#include "accumulated_count.h"

using namespace std;

vector<vector<unsigned long long>> accumulate(
    vector<vector<unsigned long long>>& count_matrix,
    unsigned long long n_rows, unsigned long long n_cols) {
    vector result(n_rows, vector<unsigned long long>(n_cols));
    result[0][0] = count_matrix[0][0];
    for (auto r = 0; r < n_rows; r++) {
        result[r][0] = count_matrix[r][0];
        for (auto c = 1; c < n_cols; c++) {
            result[r][c] = result[r][c - 1] + count_matrix[r][c];
        }
    }
    for (auto r = 1; r < n_rows; r++) {
        for (auto c = 0; c < n_cols; c++) {
            result[r][c] += result[r - 1][c];
        }
    }
    return result;
}

unsigned long long answer_query(vector<vector<unsigned long long>>& accumulated_vec,
    unsigned long long start_row, unsigned long long n_rows,
    unsigned long long start_col, unsigned long long n_cols) {
    unsigned long long sA, sB, sC, sD;
    auto end_row = start_row + n_rows - 1;
    auto end_col = start_col + n_cols - 1;
    sA = accumulated_vec[end_row][end_col];
    sB = start_col == 0 ? 0 : accumulated_vec[end_row][start_col - 1];
    sC = start_row == 0 ? 0 : accumulated_vec[start_row - 1][end_col];
    sD = start_col == 0 ? 0 : (start_row == 0 ? 0 : accumulated_vec[start_row - 1][start_col - 1]);
    return sA - sB - sC + sD;
}
