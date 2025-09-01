#include <iostream>
#include <fstream>
#include <string>
#include "TFile.h"
#include "TTree.h"
#include "TLorentzVector.h"

void tree_variables() {
    std::ifstream infile("quark_data_combined.txt");


    std::string cat;
    double px, py, pz, E;
    double m = 0.0, costheta = 0.0;

    TFile *fout = new TFile("data.root", "RECREATE");
    TTree *treeS = new TTree("TreeS", "Signal");
    TTree *treeB = new TTree("TreeB", "Background");

    treeS->Branch("m", &m, "m/D");
    treeS->Branch("costheta", &costheta, "costheta/D");

    treeB->Branch("m", &m, "m/D");
    treeB->Branch("costheta", &costheta, "costheta/D");

    while (infile >> cat >> px >> py >> pz >> E) {
        TLorentzVector Z(px, py, pz, E);
        m = Z.M();
        costheta = Z.CosTheta();

        if (cat == "s") treeS->Fill();
        else if (cat == "b") treeB->Fill();
        else std::cerr << "Catégorie inconnue : " << cat << std::endl;
    }

    fout->cd();
    treeS->Write();
    treeB->Write();
    fout->Close();
    infile.close();

    std::cout << "Fichier ROOT 'data.root' écrit avec succès." << std::endl;
}
