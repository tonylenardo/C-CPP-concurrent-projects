// Copyright 2023 Adrián Rivas <adrian.rivas@ucr.ac.cr>
// Copyright 2023 Dario Murillo <dario.murillo@ucr.ac.cr>
// Copyright 2023 Antony Picado <antony.picado@ucr.ac.cr>
// Copyright 2023 Sebastian Venegas <sebastian.venegas@ucr.ac.cr>

#ifndef GOLDBACHCALCULATOR_HPP
#define GOLDBACHCALCULATOR_HPP

#include <vector>

/// @brief  Class that calculates goldbach sums using "Criba de Eratostenes"
class GoldbachCalculator{
 public:
  /// Constructor
  GoldbachCalculator();
  /// Destructor
  ~GoldbachCalculator();
  /// @brief indicates if a numbers is in an array
  /// @param array array to search
  /// @param number  number to search
  /// @return true or false
  bool findNumber(std::vector<int64_t> array, int64_t number);
  /// @brief calculates all goldbach sums of numbers and stores it into
  /// an array
  /// @param input given array of numbers to calculate
  /// @param results given array to store the results
  /// @param sums given array to store total possible sums
  void calculateSums(std::vector<int64_t> input,
    std::vector<int64_t>& results, std::vector<int64_t>& sums);
};

#endif  // GOLDBACHCALCULATOR_HPP

