#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class InvalidFCRDataException : public std::invalid_argument {
public:
    explicit InvalidFCRDataException(const std::string& message)
        : std::invalid_argument(message) {}
};

struct Batch {
    std::string batchId;
    int birds;
    double feedKg;
    double avgWeightKg;
    int mortality;

    Batch(std::string id, int birdCount, double feed, double avgWeight, int deadBirds = 0)
        : batchId(std::move(id)),
          birds(birdCount),
          feedKg(feed),
          avgWeightKg(avgWeight),
          mortality(deadBirds) {}

    double effectiveLiveWeight() const {
        return static_cast<double>(birds - mortality) * avgWeightKg;
    }
};

class Farm {
private:
    std::string farmName;
    const double standardFCR;
    std::vector<Batch> batches;

    void validateBatch(const Batch& b) const {
        if (b.batchId.empty()) {
            throw InvalidFCRDataException("Batch ID cannot be empty.");
        }
        if (b.birds <= 0) {
            throw InvalidFCRDataException("Bird count must be greater than zero (Batch: " + b.batchId + ").");
        }
        if (b.feedKg <= 0.0) {
            throw InvalidFCRDataException("Feed consumed must be greater than zero (Batch: " + b.batchId + ").");
        }
        if (b.avgWeightKg <= 0.0) {
            throw InvalidFCRDataException("Average bird weight must be greater than zero (Batch: " + b.batchId + ").");
        }
        if (b.mortality < 0) {
            throw InvalidFCRDataException("Mortality cannot be negative (Batch: " + b.batchId + ").");
        }
        if (b.mortality >= b.birds) {
            throw InvalidFCRDataException(
                "Mortality (" + std::to_string(b.mortality) +
                ") must be less than total birds (" + std::to_string(b.birds) +
                ") in Batch: " + b.batchId + ".");
        }
    }

    std::string evaluateEfficiency(double ratio) const {
        constexpr double EPSILON = 1e-6;
        if (ratio < standardFCR - EPSILON) {
            return "BETTER";
        }
        if (ratio > standardFCR + EPSILON) {
            return "WORSE";
        }
        return "ON TARGET";
    }

public:
    static constexpr double DEFAULT_STANDARD_FCR = 1.65;

    explicit Farm(std::string name, double stdRatio = DEFAULT_STANDARD_FCR)
        : farmName(std::move(name)), standardFCR(stdRatio) {
        if (stdRatio <= 0.0) {
            throw InvalidFCRDataException("Standard FCR must be greater than zero.");
        }
    }

    double getStandardFCR() const {
        return standardFCR;
    }

    const std::vector<Batch>& getBatches() const {
        return batches;
    }

    void addBatch(const Batch& b) {
        validateBatch(b);
        batches.push_back(b);
    }

    void clearBatches() {
        batches.clear();
    }

    double fcr(const Batch& b) const {
        validateBatch(b);
        double totalWeight = static_cast<double>(b.birds) * b.avgWeightKg;
        return b.feedKg / totalWeight;
    }

    double fcr(const Batch& b, int mortalityCount) const {
        validateBatch(b);
        if (mortalityCount < 0) {
            throw InvalidFCRDataException("Mortality count cannot be negative.");
        }
        if (mortalityCount >= b.birds) {
            throw InvalidFCRDataException(
                "Mortality count (" + std::to_string(mortalityCount) +
                ") cannot equal or exceed initial bird count (" + std::to_string(b.birds) + ").");
        }
        double survivingBirds = static_cast<double>(b.birds - mortalityCount);
        double effectiveWeight = survivingBirds * b.avgWeightKg;
        return b.feedKg / effectiveWeight;
    }

    double fcr(const std::vector<Batch>& batchList) const {
        if (batchList.empty()) {
            throw InvalidFCRDataException("Cannot calculate Farm FCR: no batches available.");
        }

        double totalFeed = 0.0;
        double totalEffectiveWeight = 0.0;

        for (const auto& b : batchList) {
            validateBatch(b);
            totalFeed += b.feedKg;
            totalEffectiveWeight += b.effectiveLiveWeight();
        }

        if (totalEffectiveWeight <= 0.0) {
            throw InvalidFCRDataException("Total farm live weight must be positive.");
        }

        return totalFeed / totalEffectiveWeight;
    }

    void printReport() const {
        if (batches.empty()) {
            throw InvalidFCRDataException("No batches recorded. Add at least one batch before generating a report.");
        }

        const int width = 104;
        std::cout << "\n" << std::string(width, '=') << "\n";
        std::cout << "  POULTRY FEED CONVERSION RATIO (FCR) REPORT  |  Farm: " << farmName << "\n";
        std::cout << "  Benchmark Standard FCR: " << std::fixed << std::setprecision(2) << standardFCR
                  << "  (Lower FCR = Better Feed Efficiency)\n";
        std::cout << std::string(width, '=') << "\n";

        std::cout << std::left
                  << std::setw(10) << "Batch ID"
                  << std::right
                  << std::setw(8)  << "Birds"
                  << std::setw(8)  << "Dead"
                  << std::setw(12) << "Feed (kg)"
                  << std::setw(12) << "AvgWt (kg)"
                  << std::setw(13) << "LiveWt (kg)"
                  << std::setw(10) << "Base FCR"
                  << std::setw(10) << "Adj FCR"
                  << std::setw(9)  << "Diff"
                  << "  " << std::left << std::setw(10) << "Status"
                  << "\n";

        std::cout << std::string(width, '-') << "\n";

        int totalBirds = 0;
        int totalMortality = 0;
        double totalFeed = 0.0;
        double totalLiveWeight = 0.0;

        for (const auto& b : batches) {
            double baseFcr = fcr(b);
            double adjFcr = fcr(b, b.mortality);
            double diff = adjFcr - standardFCR;
            std::string status = evaluateEfficiency(adjFcr);

            totalBirds += b.birds;
            totalMortality += b.mortality;
            totalFeed += b.feedKg;
            totalLiveWeight += b.effectiveLiveWeight();

            std::ostringstream diffStream;
            diffStream << std::showpos << std::fixed << std::setprecision(2) << diff;

            std::cout << std::left
                      << std::setw(10) << b.batchId
                      << std::right << std::fixed << std::setprecision(2)
                      << std::setw(8)  << b.birds
                      << std::setw(8)  << b.mortality
                      << std::setw(12) << b.feedKg
                      << std::setw(12) << b.avgWeightKg
                      << std::setw(13) << b.effectiveLiveWeight()
                      << std::setw(10) << baseFcr
                      << std::setw(10) << adjFcr
                      << std::setw(9)  << diffStream.str()
                      << "  " << std::left << std::setw(10) << status
                      << "\n";
        }

        std::cout << std::string(width, '-') << "\n";

        double farmFcr = fcr(batches);
        double farmDiff = farmFcr - standardFCR;
        std::string farmStatus = evaluateEfficiency(farmFcr);

        std::ostringstream farmDiffStream;
        farmDiffStream << std::showpos << std::fixed << std::setprecision(2) << farmDiff;

        std::cout << std::left
                  << std::setw(10) << "FARM AVG"
                  << std::right << std::fixed << std::setprecision(2)
                  << std::setw(8)  << totalBirds
                  << std::setw(8)  << totalMortality
                  << std::setw(12) << totalFeed
                  << std::setw(12) << "-"
                  << std::setw(13) << totalLiveWeight
                  << std::setw(10) << "-"
                  << std::setw(10) << farmFcr
                  << std::setw(9)  << farmDiffStream.str()
                  << "  " << std::left << std::setw(10) << farmStatus
                  << "\n";

        std::cout << std::string(width, '=') << "\n";
        double mortalityRate = (static_cast<double>(totalMortality) / totalBirds) * 100.0;
        std::cout << "  Overall Mortality Rate : " << std::fixed << std::setprecision(2) << mortalityRate << "%\n";
        std::cout << "  Farm Efficiency Verdict: " << farmStatus
                  << " (" << farmDiffStream.str() << " vs standard " << standardFCR << ")\n";
        std::cout << std::string(width, '=') << "\n";
    }
};

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void loadSampleData(Farm& farm) {
    farm.clearBatches();
    farm.addBatch(Batch("B-101", 1000, 3100.0, 2.00, 20));
    farm.addBatch(Batch("B-102", 1200, 4150.0, 2.05, 60));
    farm.addBatch(Batch("B-103",  800, 2500.0, 1.95, 10));
    farm.addBatch(Batch("B-104", 1500, 4950.0, 2.00,  0));
    std::cout << "Loaded 4 sample poultry batches.\n";
}

void addBatchInteractive(Farm& farm) {
    std::string id;
    int birds = 0, mortality = 0;
    double feed = 0.0, avgWeight = 0.0;

    std::cout << "Enter Batch ID (e.g., B-105): ";
    std::cin >> id;
    std::cout << "Enter Initial Bird Count: ";
    if (!(std::cin >> birds)) { clearInputBuffer(); throw InvalidFCRDataException("Invalid numeric input for bird count."); }
    std::cout << "Enter Total Feed Consumed (kg): ";
    if (!(std::cin >> feed)) { clearInputBuffer(); throw InvalidFCRDataException("Invalid numeric input for feed."); }
    std::cout << "Enter Average Weight per Bird (kg): ";
    if (!(std::cin >> avgWeight)) { clearInputBuffer(); throw InvalidFCRDataException("Invalid numeric input for weight."); }
    std::cout << "Enter Mortality Count (0 if none): ";
    if (!(std::cin >> mortality)) { clearInputBuffer(); throw InvalidFCRDataException("Invalid numeric input for mortality."); }

    farm.addBatch(Batch(id, birds, feed, avgWeight, mortality));
    std::cout << "Batch '" << id << "' added successfully.\n";
}

void simulateMortalityScenario(const Farm& farm) {
    const auto& batches = farm.getBatches();
    if (batches.empty()) {
        throw InvalidFCRDataException("No batches available to simulate.");
    }

    std::string targetId;
    int testMortality = 0;
    std::cout << "Enter existing Batch ID to test: ";
    std::cin >> targetId;
    std::cout << "Enter simulated mortality count: ";
    if (!(std::cin >> testMortality)) {
        clearInputBuffer();
        throw InvalidFCRDataException("Invalid numeric input for simulated mortality.");
    }

    for (const auto& b : batches) {
        if (b.batchId == targetId) {
            double base = farm.fcr(b);
            double simulated = farm.fcr(b, testMortality);
            std::cout << std::fixed << std::setprecision(2)
                      << "\nSimulation for " << b.batchId << ":\n"
                      << "  Baseline FCR (0 mortality)           : " << base << "\n"
                      << "  Simulated FCR (" << testMortality << " birds lost)     : " << simulated << "\n"
                      << "  Impact of Mortality                  : +" << (simulated - base) << "\n";
            return;
        }
    }
    throw InvalidFCRDataException("Batch ID '" + targetId + "' not found.");
}

void runValidationTests(Farm& farm) {
    std::cout << "\n--- Running Exception Handling Verification ---\n";
    auto testCase = [](const std::string& label, auto fn) {
        try {
            fn();
            std::cout << "[FAIL] " << label << " did not throw.\n";
        } catch (const InvalidFCRDataException& e) {
            std::cout << "[PASS] " << label << " -> Caught: " << e.what() << "\n";
        }
    };

    testCase("Negative feed", [&]() {
        farm.fcr(Batch("ERR-1", 500, -100.0, 2.0, 0));
    });
    testCase("Zero bird count", [&]() {
        farm.fcr(Batch("ERR-2", 0, 500.0, 2.0, 0));
    });
    testCase("Mortality >= birds", [&]() {
        Batch b("ERR-3", 100, 300.0, 2.0, 0);
        farm.fcr(b, 100);
    });
    testCase("Empty farm FCR", [&]() {
        std::vector<Batch> emptyList;
        farm.fcr(emptyList);
    });
}

int main() {
    Farm farm("Green Valley Poultry Farm", Farm::DEFAULT_STANDARD_FCR);
    loadSampleData(farm);

    int choice = 0;
    while (true) {
        std::cout << "\n=== Poultry Feed Conversion Calculator (P238) ===\n"
                  << "1. Print FCR Report\n"
                  << "2. Add New Batch\n"
                  << "3. Simulate Mortality Impact on a Batch\n"
                  << "4. Reload Sample Data\n"
                  << "5. Run Exception Validation Tests\n"
                  << "6. Exit\n"
                  << "Select an option (1-6): ";

        if (!(std::cin >> choice)) {
            clearInputBuffer();
            std::cerr << "Error: Please enter a valid menu number.\n";
            continue;
        }

        try {
            switch (choice) {
                case 1:
                    farm.printReport();
                    break;
                case 2:
                    addBatchInteractive(farm);
                    break;
                case 3:
                    simulateMortalityScenario(farm);
                    break;
                case 4:
                    loadSampleData(farm);
                    break;
                case 5:
                    runValidationTests(farm);
                    break;
                case 6:
                    std::cout << "Exiting Poultry Feed Conversion Calculator.\n";
                    return 0;
                default:
                    std::cout << "Invalid choice. Please select between 1 and 6.\n";
            }
        } catch (const InvalidFCRDataException& ex) {
            std::cerr << "\n[Validation Error] " << ex.what() << "\n";
        } catch (const std::exception& ex) {
            std::cerr << "\n[Unexpected Error] " << ex.what() << "\n";
        }
    }
}

