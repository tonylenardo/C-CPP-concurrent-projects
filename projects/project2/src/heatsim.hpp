// Copyright 2023 Adrián Rivas <adrian.rivas@ucr.ac.cr>
// Copyright 2023 Dario Murillo <dario.murillo@ucr.ac.cr>
// Copyright 2023 Antony Picado <antony.picado@ucr.ac.cr>
// Copyright 2023 Sebastian Venegas <sebastian.venegas@ucr.ac.cr>

#include <iostream>
#include <string.h>
#include <vector>
#include <exception>

/// @brief Struct to store each parameter of the differente jobs
typedef struct data {
  std::string plate;
  float delta_time;
  float difusion;
  float dimensions;
  float sensibility;
} data_t;

/// Main class to simulate heat transfer
class heatsim {
 private:
  /// Vector that contains the data from txt file
  std::vector<std::string> info;
  /// Vector that separates each data into the corresponding job
  std::vector<data_t> jobs;
  /// Path of the file
  std::string path;
 public:
  /// @brief Default constructor
  heatsim(){};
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
  ~heatsim(){};
};
