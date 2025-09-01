#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <iomanip>
#include <cmath>

using namespace std;

struct Particle {
    int id;
    int status;
    int mother1;
    int mother2;
    int color1;
    int color2;
    double px;
    double py;
    double pz;
    double E;
    double mass;
    double ctau;
    double spin;
};

void processLHEFile(const string& inputFilename, ofstream& outputFile, char label) {
    ifstream inputFile(inputFilename);
    if (!inputFile.is_open()) {
        cerr << "Erreur : impossible d'ouvrir " << inputFilename << endl;
        return;
    }

    string line;
    bool inEvent = false;
    vector<Particle> quarks;
    int eventCount = 0;

    while (getline(inputFile, line)) {
        if (line.find("<event>") != string::npos) {
            inEvent = true;
            quarks.clear();
            continue;
        }

        if (line.find("</event>") != string::npos) {
            inEvent = false;
            eventCount++;

            // Reconstruire le quadrivecteur Z à partir des quarks
            if (quarks.size() >= 2) {
                double Z_px = 0.0, Z_py = 0.0, Z_pz = 0.0, Z_E = 0.0;

                for (const auto& q : quarks) {
                    Z_px += q.px;
                    Z_py += q.py;
                    Z_pz += q.pz;
                    Z_E += q.E;
                }

                // Écrire dans le fichier de sortie
                outputFile << label << " "
                << scientific << setprecision(10)
                << Z_px << " " << Z_py << " " << Z_pz << " " << Z_E << "\n";
            }
            continue;
        }

        if (inEvent) {
            // Ignorer la ligne d'en-tête de l'événement
            if (line.find_first_not_of(' ') == 0 && isdigit(line[0])) {
                continue;
            }

            istringstream iss(line);
            Particle p;
            iss >> p.id >> p.status >> p.mother1 >> p.mother2 >> p.color1 >> p.color2
            >> p.px >> p.py >> p.pz >> p.E >> p.mass >> p.ctau >> p.spin;

            // Sélectionner seulement les quarks/antiquarks finaux (status = 1)
            if (abs(p.id) >= 1 && abs(p.id) <= 6 && p.status == 1) {
                quarks.push_back(p);
            }
        }
    }

    inputFile.close();
    cout << "Traitement de " << inputFilename << " terminé. "
    << eventCount << " événements traités." << endl;
}

int main() {
    const string outputFilename = "quark_data_combined.txt";
    ofstream outputFile(outputFilename);

    if (!outputFile.is_open()) {
        cerr << "Erreur : impossible de créer " << outputFilename << endl;
        return 1;
    }

    // En-tête du fichier de sortie
    outputFile << "# Format: label px py pz E (label = 's' pour signal, 'b' pour background)\n";
    outputFile << "# Toutes les valeurs sont en notation scientifique\n";

    // Traiter le fichier signal
    processLHEFile("hqq.lhe", outputFile, 's');

    // Traiter le fichier background
    processLHEFile("qqff.lhe", outputFile, 'b');

    outputFile.close();
    cout << "Extraction terminée. Données sauvegardées dans " << outputFilename << endl;

    return 0;
}
