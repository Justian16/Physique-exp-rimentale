#include "TFile.h"
#include "TCanvas.h"
#include "TH1F.h"
#include "TLegend.h"
#include "TStyle.h"
#include "TPad.h"

void scaling() {
    TFile *f = TFile::Open("TMVAC.root");
    f->cd("dataset/InputVariables_Id");

    TCanvas *c1 = new TCanvas("c1", "Histogram", 800, 1200);
    c1->Divide(1, 2);



    double effsig = 0.9524;
    double effbkg = 0.288;

    // --- Variable 1: "m"
    c1->cd(1);
    TH1F* histms1 = (TH1F*)gDirectory->Get("m__Signal_Id");
    TH1F* histmb1 = (TH1F*)gDirectory->Get("m__Background_Id");
    histms1->Scale(effsig);
    histmb1->Scale(effbkg);
    histms1->SetLineColor(kRed);
    histmb1->SetLineColor(kBlue);
    histms1->SetLineWidth(2);
    histmb1->SetLineWidth(2);
    histms1->Draw("HIST");
    histmb1->Draw("HIST SAME");
    auto legend = new TLegend(0.6, 0.75, 0.88, 0.88);
    legend->AddEntry(histms1, "Signal", "l");
    legend->AddEntry(histmb1, "Background", "l");
    legend->SetBorderSize(0);
    legend->Draw();



    // --- Variable 3: "costheta"
    c1->cd(2);
    TH1F* histms3 = (TH1F*)gDirectory->Get("costheta__Signal_Id");
    TH1F* histmb3 = (TH1F*)gDirectory->Get("costheta__Background_Id");
    histms3->Scale(effsig);
    histmb3->Scale(effbkg);
    histms3->SetLineColor(kRed);
    histmb3->SetLineColor(kBlue);
    histms3->SetLineWidth(1);
    histmb3->SetLineWidth(1);
    histms3->Draw("HIST");
    histmb3->Draw("HIST SAME");



    // Save and clean up
    c1->SaveAs("histogram.pdf");
    f->Close();
}
