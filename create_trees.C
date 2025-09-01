#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include "TFile.h"
#include "TTree.h"
#include "TLorentzVector.h"

struct EventData {
    char type;
    double px, py, pz, E;
};

std::vector<EventData> readDataFile(const std::string& filename) {
    std::vector<EventData> events;
    std::ifstream file(filename);
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        EventData event;
        std::istringstream iss(line);
        if (!(iss >> event.type >> event.px >> event.py >> event.pz >> event.E)) continue;
        events.push_back(event);
    }
    return events;
}

void create_trees() {
    const std::string inputFilename = "quark_data_combined.txt";
    const std::string outputFilename = "data.root";

    std::vector<EventData> events = readDataFile(inputFilename);
    if (events.empty()) {
        std::cerr << "No valid events found.\n";
        return;
    }

    TFile* outputFile = new TFile(outputFilename.c_str(), "RECREATE");
    TTree* treeS = new TTree("treeS", "Signal events");
    TTree* treeB = new TTree("treeB", "Background events");

    Float_t m, cos_theta;
    TLorentzVector vec;
    treeS->Branch("m", &m, "m/F");
    treeS->Branch("cos", &cos_theta, "cos/F");
    treeB->Branch("m", &m, "m/F");
    treeB->Branch("cos", &cos_theta, "cos/F");

    for (const auto& event : events) {
        vec.SetPxPyPzE(event.px, event.py, event.pz, event.E);
        m = vec.M();
        cos_theta = vec.CosTheta();

        if (event.type == 's') {
            treeS->Fill();
        } else if (event.type == 'b') {
            treeB->Fill();
        }
    }

    outputFile->Write();
    outputFile->Close();

    std::cout << "Saved " << outputFilename << " with "
              << treeS->GetEntries() << " signal and "
              << treeB->GetEntries() << " background events.\n";
}
