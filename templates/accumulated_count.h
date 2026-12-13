//
// Created by worstgirlinitalyyy on 13/12/26.
//

#ifndef TEMPLATES_ACCUMULATED_COUNT_H
#define TEMPLATES_ACCUMULATED_COUNT_H
#include <vector>

std::vector<std::vector<unsigned long long>> accumulate(
    std::vector<std::vector<unsigned long long>>& count_matrix,
    unsigned long n_rows, unsigned long long n_cols);

unsigned long long answer_query(
    std::vector<std::vector<unsigned long long>>& accumulated_vec,
    unsigned long long start_row, unsigned long long n_rows,
    unsigned long long start_col, unsigned long long n_cols);

#endif //TEMPLATES_ACCUMULATED_COUNT_H
