// ER_Triage.cpp
#include <iostream>
#include <queue>
#include <vector>
#include <fstream>
#include <sstream>
#include <stdexcept>

struct Patient {
    std::string name;
    int priority;

    bool operator<(const Patient& other) const {
        return priority < other.priority; // max-heap
    }
};

class TriageQueue {
private:
    std::priority_queue<Patient> heap;
    std::ofstream logFile;
public:

    
    TriageQueue() {
        logFile.open("log.txt");
		logFile << "Triage Queue Log\n\n";
    }

    ~TriageQueue() {
        if (logFile) {
            logFile.close();
        }
	}
    

    void enqueue(const Patient& patient) {
        // insert the patient into the queue
		std::cout << "Inserting: " << patient.name << std::endl;
		logFile << "Inserting: " << patient.name << std::endl;
		heap.push(patient);
        // Call visualize to display and log the entire queue
		visualize();
		logFile << std::endl;
		std::cout << std::endl;
    }

    Patient dequeue() {
        // if the queue is empty throw an exception
        if (isEmpty()) {
			throw std::runtime_error("Queue is empty");
		}

        // Display and log the patient treated and their priority
		const Patient& patient = heap.top();
		std::cout << "Treated patient: " << patient.name << "\t" << patient.priority << std::endl;
		logFile << "Treated patient: " << patient.name << "\t" << patient.priority << std::endl;
        heap.pop();

        // Call visualize to display and log the entire queue
		visualize();
		logFile << std::endl;
		std::cout << std::endl;

        // Return the dequeued patient
		return patient;
    }

    Patient peek() const {
        // Return the patient at the root or throw exception if the heap is empty
        if (isEmpty())
        {
			throw std::runtime_error("Queue is empty");
        }

        return heap.top();
    }

    bool isEmpty() const {
        return heap.empty();
    }


    void visualize() {
        // Print the contents of the current priority queue
        // to both the display and the log file
        std::priority_queue<Patient> temp(heap);
        while (!temp.empty())
        {
            const Patient patient = temp.top();
            std::cout << patient.name << "\t" << patient.priority << std::endl;
			logFile << patient.name << "\t" << patient.priority << std::endl;
			temp.pop();
        }

		
    }

    void loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        std::string line;
        while (getline(file, line)) {
            std::istringstream iss(line);
            std::string name;
            int priority;
            if (iss >> name >> priority) {
                enqueue({name, priority});
            }
        }
    }


    std::ofstream& getLogFile() {
        return logFile;
    }
};

int main() {
    
    TriageQueue triage;

	std::cout << "Loading patients from file..." << std::endl;

    triage.loadFromFile("patients.txt");

    int patientCount = 0;

	std::cout << "\nTreating patients..." << std::endl;
	triage.getLogFile() << "Treating patients...\n" << std::endl;

    try
    {
        while (!triage.isEmpty())
        {

			std::cout << "Next in queue: " << triage.peek().name << std::endl;
			triage.getLogFile() << "Next in queue: " << triage.peek().name << std::endl;
            triage.dequeue();
            patientCount++;
        }

		std::cout << "\nTotal patients treated: " << patientCount << std::endl;
		triage.getLogFile() << "\nTotal patients treated: " << patientCount << std::endl;
    }
    catch (const std::runtime_error& e)
    {
		std::cout << "Error: " << e.what() << std::endl;
        return -1;
	}



    return 0;
}
