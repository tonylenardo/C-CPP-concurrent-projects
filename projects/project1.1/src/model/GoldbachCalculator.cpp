// Copyright 2023 Adrián Rivas <adrian.rivas@ucr.ac.cr>
// Copyright 2023 Dario Murillo <dario.murillo@ucr.ac.cr>
// Copyright 2023 Antony Picado <antony.picado@ucr.ac.cr>
// Copyright 2023 Sebastian Venegas <sebastian.venegas@ucr.ac.cr>

#include <iostream>
#include "GoldbachCalculator.hpp"

GoldbachCalculator::GoldbachCalculator() {
}

GoldbachCalculator::~GoldbachCalculator() {
}

bool GoldbachCalculator::findNumber(std::vector<size_t> array, size_t number) {
  for (size_t i = 0; i < array.size(); i++) {
    if (array[i] == number) {
      return true;
    }
  }
  return false;
}

void GoldbachCalculator::calculateSums(std::vector<size_t> input
  , std::vector<size_t>& results, std::vector<size_t>& sums) {
  for (size_t i = 0; i < input.size(); i++) {
    unsigned int numero = input[i];
    size_t totalSums = 0;
    if (numero <= 5) {
      // invalid number.
      results.push_back(0);
    } else {
      /// Get all primes from < numero.
      std::vector<bool> isPrime(numero, true);
      std::vector<size_t> primes;

      isPrime[0] = false;
      isPrime[1] = false;

      for (int i = 2; i < numero; i++) {
        if (isPrime[i]) {
          primes.push_back(i);
          for (int j = 2; j * i < numero; j++) {
            isPrime[j * i] = 0;
          }
        }
      }

      /// Goldbach starts here.
      if (numero % 2 == 0) {
        for (size_t i = 0; i < primes.size(); i++) {
          size_t resultado = numero - primes[i];
          if (findNumber(primes, resultado) && resultado >= primes[i]) {
            results.push_back(primes[i]);
            results.push_back(resultado);
            totalSums++;
          }
        }   
      } else {
        for (size_t i = 0; i < primes.size(); i++) {
          for (size_t j = i; j < primes.size(); j++) {
            size_t suma = primes[i] + primes[j];
            if (suma % 2 == 0) {
              size_t resultado = numero - suma;
              if (findNumber(primes, resultado) && resultado >= primes[j]) {
                results.push_back(primes[i]);
                results.push_back(primes[j]);
                results.push_back(resultado);
                totalSums++;
              }
            }
          }  // end for size odd numbers.
        }  // end for size odd numbers.
      }  // end if number odd.
    }  // end if number > 5.
    sums.push_back(totalSums);
  }  // end for total numbers.
}  // end subrutine.
