// Copyright 2023 Adrián Murillo <adrian.rivas@ucr.ac.cr>
// Copyright 2023 Dario Murillo <dario.murillo@ucr.ac.cr>
// Copyright 2023 Antony Picado <antony.picado@ucr.ac.cr>
// Copyright 2023 Sebastian Venegas <sebastian.venegas@ucr.ac.cr>

#ifndef GOLDBACHCALCULATOR_HPP
#define GOLDBACHCALCULATOR_HPP

#include <vector>

class GoldbachCalculator{
protected:
  /// Total of sums
  int sums;
public:
  GoldbachCalculator();
  ~GoldbachCalculator();
  /// @brief indicates if a numbers is in an array
  /// @param arreglo array to search
  /// @param numero  number to search
  /// @return true or false
  bool findNumber(std::vector<size_t> array, size_t number);
  /// @brief calculates all goldbach sums of numbers and stores it into 
  /// an array
  /// @param input given array of numbers to calculate
  /// @param arreglo given array to store the results
  void calculateSums(std::vector<size_t> input, std::vector<size_t> results);
};

#endif  // GOLDBACHCALCULATOR_HPP

