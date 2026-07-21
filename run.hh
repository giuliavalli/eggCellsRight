#ifndef RUN_HH
#define RUN_HH

#include "construction.hh"

#include "G4UserRunAction.hh"
#include "G4Run.hh"
#include "G4Event.hh"
#include "G4AnalysisManager.hh"
#include "G4AccumulableManager.hh"
#include "G4RunManager.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4LogicalVolume.hh"
#include "G4UnitsTable.hh"
#include "G4SystemOfUnits.hh"

class MyRunAction : public G4UserRunAction
{
public:
	MyRunAction();
	~MyRunAction();
	
	virtual void BeginOfRunAction(const G4Run*);
    virtual void EndOfRunAction(const G4Run*);
    
    void AddTotEdepC (G4double fEdepC);
    void AddTotEdepN (G4double fEdepN);
    
private:
    G4AccValue<G4double> fTotEdepC=0.;
    G4AccValue<G4double> fTotEdepC2=0.;
    G4AccValue<G4double> fTotEdepN=0.;
    G4AccValue<G4double> fTotEdepN2=0.;
};

#endif
