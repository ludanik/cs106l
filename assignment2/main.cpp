/*
 * CS106L Assignment 2: Marriage Pact
 * Created by Haven Whitney with modifications by Fabio Ibanez & Jacob Roberts-Baca.
 *
 * Welcome to Assignment 2 of CS106L! Please complete each STUDENT TODO
 * in this file. You do not need to modify any other files.
 *
 */

#include <cstddef>
#include <fstream>
#include <iostream>
#include <sstream>
#include <queue>
#include <set>
#include <string>
#include <unordered_set>

std::string kYourName = "Ian Ludanik"; // Don't forget to change this!

/**
 * Takes in a file name and returns a set containing all of the applicant names as a set.
 *
 * @param filename  The name of the file to read.
 *                  Each line of the file will be a single applicant's name.
 * @returns         A set of all applicant names read from the file.
 *
 * @remark Feel free to change the return type of this function (and the function
 * below it) to use a `std::unordered_set` instead. If you do so, make sure
 * to also change the corresponding functions in `utils.h`.
 */
std::set<std::string> get_applicants(std::string filename) {
  std::set<std::string> name_set; 

  std::ifstream ifs("students.txt");

  if (!ifs.is_open()) {
    return name_set;
  }

  while (!ifs.eof()) {
    std::string line;
    std::getline(ifs, line);
    if (!line.empty()) {
      name_set.insert(line);
    }
  }

  for (const auto& name : name_set) {
    std::cout << name << "\n";
  }

  return name_set;
}

// compute initials
std::string compute_initials(const std::string& name) {
  // use stringstream to split spaces
  std::stringstream ss(name);

  std::string first;
  std::string last;

  ss >> first >> last;

  std::cout << "first " << first << " last " << last << '\n';
  
  // assuming every name is perfectly formatted

  if (first.empty() || last.empty()) {
    return "";
  }

  std::string concat("AB");
  concat.at(0) = first.at(0);
  concat.at(1) = last.at(0);
  
  return concat;
} 

/**
 * Takes in a set of student names by reference and returns a queue of names
 * that match the given student name.
 *
 * @param name      The returned queue of names should have the same initials as this name.
 * @param students  The set of student names.
 * @return          A queue containing pointers to each matching name.
 */
std::queue<const std::string*> find_matches(std::string name, std::set<std::string>& students) {
  std::queue<const std::string*> ptr_queue;

  std::string my_initials = compute_initials(kYourName);

  std::cout << my_initials << '\n';

  for (const auto& name : students) {
    std::cout << "name " << name << "\n";
    if (compute_initials(name) == my_initials) {
      ptr_queue.push(&name);
    }
  }

  return ptr_queue;
}


/**
 * Takes in a queue of pointers to possible matches and determines the one true match!
 *
 * You can implement this function however you'd like, but try to do something a bit
 * more complicated than a simple `pop()`.
 *
 * @param matches The queue of possible matches.
 * @return        Your magical one true love.
 *                Will return "NO MATCHES FOUND." if `matches` is empty.
 */
std::string get_match(std::queue<const std::string*>& matches) {
  if (matches.empty()) {
    return "NO MATCHES FOUND.";
  }

  if (matches.back()->empty()) {
    return "NO MATCHES FOUND.";
  }

  return *matches.back();
}

/* #### Please don't remove this line! #### */
#include "autograder/utils.hpp"
