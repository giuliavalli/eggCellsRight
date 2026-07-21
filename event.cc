#include "event.hh"

using namespace std;

MyEventAction::MyEventAction(MyRunAction* runAction): fRunAction(runAction)
{}

MyEventAction::~MyEventAction()
{}

void MyEventAction::BeginOfEventAction(const G4Event*)
{
    //G4cout << "Checkpoint: entra in BeginOfEventAction" << G4endl;
	fEdepC = 0.;
	fEdepN = 0.;
}


void MyEventAction::EndOfEventAction(const G4Event* event)
{
    //G4cout << "Checkpoint: entra in EndOfEventAction" << G4endl;
    
    // accumulate statistics in run action
    fRunAction->AddTotEdepC(fEdepC);
    fRunAction->AddTotEdepN(fEdepN);

}

