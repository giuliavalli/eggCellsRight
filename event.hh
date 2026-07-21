#ifndef EVENT_HH
#define EVENT_HH

#include "G4UserEventAction.hh"
#include "G4UserRunAction.hh"
#include "G4Event.hh"
#include "G4AnalysisManager.hh"
#include "construction.hh"
#include "run.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4AccumulableManager.hh"
#include "globals.hh"

#include <cmath>
#include <vector>

using namespace std;

class MyEventAction : public G4UserEventAction
{
public:
	MyEventAction(MyRunAction*);
	~MyEventAction();
	
	virtual void BeginOfEventAction(const G4Event*);
	virtual void EndOfEventAction(const G4Event* event);
	
	void AddEdepC(G4double edepC) {fEdepC += edepC; }
	void AddEdepN(G4double edepN) {fEdepN += edepN; }

private:	 
    MyRunAction* fRunAction = nullptr;
    G4double fEdepC = 0.;
    G4double fEdepN = 0.;

};

#endif
