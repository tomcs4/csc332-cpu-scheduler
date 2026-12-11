// BUILD: make	RUN: ./cpusim input.txt
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "simulator.h"

// reads one whole number >= 0 (rejects letters, negatives and decimals)
static bool readNumber(std::istream& in, int& value) {
	std::string word;
	if (!(in >> word) || word.size() > 7 || word.find_first_not_of("0123456789") != std::string::npos) return false;
	value = std::stoi(word);
	return true;
}

// reads process scheduling data from a text file and fills the list with those processes, returning true if successful or false if an error occurs
static bool readJobs(const std::string& path, std::vector<Process>& jobs) {
	std::ifstream in(path);
	if (!in) { std::cerr << "Cannot open " << path << '\n'; return false; }
	int n = 0;
	if (!readNumber(in, n) || n == 0) { std::cerr << "First line must be a positive process count\n"; return false; }
	for (int i = 0; i < n; ++i) {
		Process p = Process();
		if (!readNumber(in, p.number) || !readNumber(in, p.arrival) || !readNumber(in, p.cpuTime) || p.cpuTime == 0) {
			std::cerr << "Bad or missing data for process line " << (i + 1) << '\n';
			return false;
		}
		jobs.push_back(p);
	}
	return true;
}
// rest here is j the in/out pipeline for the scheduling sim
static void report(std::ostream& out, const std::vector<Process>& jobs) {
	printResult(out, "Shortest Job First (SJF) (non-preemptive)", runSJF(jobs));
	printResult(out, "Shortest Remaining Time Next (SRTN) (preemptive)", runSRTN(jobs));
	printResult(out, "First Come First Served (FCFS)", runFCFS(jobs));
}

int main(int argc, char* argv[]) {
	std::vector<Process> jobs;
	if (!readJobs(argc > 1 ? argv[1] : "input.txt", jobs)) return 1;
	report(std::cout, jobs);
	std::ofstream file("output.txt");
	report(file, jobs);
	return 0;
}
// sorry everything got so complicated :(
// I thought we could just use the 305 lab but there were more requirements 
// in this one so it was easier to reformat everything.
// - thomas