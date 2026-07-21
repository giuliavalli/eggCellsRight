#include "stepping.hh"

MySteppingAction::MySteppingAction(MyEventAction *eventAction)
{
	fEventAction = eventAction;
}

MySteppingAction::~MySteppingAction()
{}

void MySteppingAction::UserSteppingAction(const G4Step *step)
{
    //G4cout << "Checkpoint: entra in BeginOfRunAction" << G4endl;
    // get volume of the current step
	G4LogicalVolume *volume = step->GetPreStepPoint()->GetTouchableHandle()->GetVolume()->GetLogicalVolume();
	
	const MyCellConstruction *cellConstruction = static_cast<const MyCellConstruction*> (G4RunManager::GetRunManager()->GetUserDetectorConstruction());
	
	fScoringVolume1 = cellConstruction->GetScoringVolume1();
	fScoringVolume2 = cellConstruction->GetScoringVolume2();
	
	if(volume != fScoringVolume1)
	{
		if(volume == fScoringVolume2)
		{
			G4double edepN = step->GetTotalEnergyDeposit();
			fEventAction->AddEdepN(edepN);
		}
		else return;
	}
	
	else 
	{
		G4double edepC = step->GetTotalEnergyDeposit();
		fEventAction->AddEdepC(edepC);
	}
}
