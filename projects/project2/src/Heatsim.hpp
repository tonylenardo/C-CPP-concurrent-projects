// Copyright 2023 Adrián Rivas <adrian.rivas@ucr.ac.cr>
// Copyright 2023 Dario Murillo <dario.murillo@ucr.ac.cr>
// Copyright 2023 Antony Picado <antony.picado@ucr.ac.cr>
// Copyright 2023 Sebastian Venegas <sebastian.venegas@ucr.ac.cr>

#ifndef HEATSIM_HPP
#define HEATSIM_HPP

#include <iostream>
#include <string.h>
#include <vector>
#include <exception>

#include "Common.hpp"

/// Main class to simulate heat transfer
class HeatSim {
 private:
  /// Vector that contains the data from txt file
  std::vector<std::string> info;
  /// Vector that separates each data into the corresponding job
  std::vector<data_t> jobs;
  /// Path of the file
  std::string path;
 public:
  /// @brief Default constructor
  HeatSim(){};
  /// @brief Simulation controler
  /// @param argv arguments
  void run(char *argv[]);
  /// @brief Function to analize the arguments and store the needed information
  /// @param argv arguments
  void analyze_arguments(char *argv[]);
  /// @brief Extracts data from info vector to separate it in another vector
  void extract_data();
  /// @brief Extracts data from binary file to create and fill a matrix
  void fill_matrix();
  /// @brief Simulate heat transimition
  void transfer_heat(int index);
  /// @brief Simulate the state change of a celd
  /// @param index index of job we are working with
  bool state_change(int index);
  /// @brief Calculates new temperature of a celd
  /// @param index index of job we are working with
  double calculate_temp(int index, int row, int col);
  /// @brief Destructor
  ~HeatSim(){};
};

#endif  // HEADSIM_HPP