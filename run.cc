
#include "run.hh"

#include "G4VSolid.hh"
#include "G4Sphere.hh"

#include <fstream>

MyRunAction::MyRunAction()
{
    //G4cout << "Checkpoint: entra in RunAction" << G4endl;
    // add new units for dose
    const G4double mGy = 1.e-3*gray;
    const G4double uGy = 1.e-6*gray;
    const G4double nGy  = 1.e-9*gray;
    const G4double pGy  = 1.e-12*gray;
	//G4cout << "3" << G4endl;
    
    new G4UnitDefinition("milligray", "mGy" , "Dose", mGy);
    new G4UnitDefinition("microgray", "uGy" , "Dose", uGy);
    new G4UnitDefinition("nanogray" , "nGy"  , "Dose", nGy);
    new G4UnitDefinition("picogray" , "pGy"  , "Dose", pGy);
   
// Register accumulable to the accumulable manager
    G4AccumulableManager* accumulableManager = G4AccumulableManager::Instance();
    accumulableManager->Register(fTotEdepC);
    accumulableManager->Register(fTotEdepC2);
    accumulableManager->Register(fTotEdepN);
    accumulableManager->Register(fTotEdepN2);
}

MyRunAction::~MyRunAction()
{}

void MyRunAction::BeginOfRunAction(const G4Run* run)
{
    // reset accumulables to their initial values
    G4AccumulableManager* accumulableManager = G4AccumulableManager::Instance();
    accumulableManager->Reset();
}

void MyRunAction::EndOfRunAction(const G4Run* run)
{
    //G4cout << "Checkpoint: entra in EndOfRunAction" << G4endl;
    G4int nofEvents = run->GetNumberOfEvent();
    if (nofEvents == 0) return;

    // Merge accumulables
    G4AccumulableManager* accumulableManager = G4AccumulableManager::Instance();
            accumulableManager->Merge();
    
    // Compute dose = total energy deposit in a run and its variance
    G4double edeptotC  = fTotEdepC.GetValue();
    G4double edeptotC2 = fTotEdepC2.GetValue();
    
    G4double edeptotN  = fTotEdepN.GetValue();
    G4double edeptotN2 = fTotEdepN2.GetValue();
    
    G4double rmsC = (edeptotC2+edeptotN2) - (edeptotC+edeptotN)*(edeptotC+edeptotN)/nofEvents;
    if (rmsC > 0.) rmsC = std::sqrt(rmsC); else rmsC = 0.;
    
    G4double rmsN = edeptotN2 - edeptotN*edeptotN/nofEvents;
    if (rmsN > 0.) rmsN = std::sqrt(rmsN); else rmsN = 0.;
    
    const auto cellConstruction = static_cast<const MyCellConstruction*>(
      G4RunManager::GetRunManager()->GetUserDetectorConstruction());
    
    G4double massCito = cellConstruction->GetScoringVolume1()->GetMass();
    G4cout << "massCito " << massCito/g << G4endl;
    G4double massNucleo = cellConstruction->GetScoringVolume2()->GetMass();
    G4cout << "massNucleo " << massNucleo/g << G4endl;
    
    G4double massCell = massNucleo + massCito;
    
    G4int events = G4RunManager::GetRunManager()->GetNumberOfEventsToBeProcessed();
   
    G4double doseC = (edeptotC+edeptotN)/(massCell*events);
    G4double rmsDoseC = rmsC/(massCell*events);
    
    G4double doseN = edeptotN/(massNucleo*events);
    G4double rmsDoseN = rmsN/(massNucleo*events);
    
    if (IsMaster()) {
        G4cout
        << G4endl
        << "--------------------End of Global Run-----------------------"
        << G4endl;
        
        static int cellIndex = 0;  // contatore statico
            std::ostringstream cellName;
            cellName << "logicSphere_" << cellIndex++;
        
        G4LogicalVolume* lv = G4LogicalVolumeStore::GetInstance()->GetVolume(cellName.str().c_str());
        
        G4VSolid* solid = lv->GetSolid();
        G4Sphere* sphere = static_cast<G4Sphere*>(solid);
        G4double outer_radius = sphere->GetOuterRadius();
        
        G4cout << "outer_radius = " << outer_radius/um << G4endl;
        
        //save output in the file "output_i.txt". Il file è in modalità append, quindi ricordati di cancellare il contenuto prima di ogni simulazione
        std::ofstream outFile("output_5.txt", std::ios::app);
        if (outFile.is_open()) {
            outFile
            << outer_radius/um
            << " "
            << doseN/(1.e-6*gray) << " " << rmsDoseN/(1.e-6*gray)
            << G4endl;
            
            outFile.close();
            
        } else {
            G4cerr << "Errore nell'apertura del file!" << G4endl;
        }
    }
    else {
      G4cout
       << G4endl
       << "--------------------End of Local Run------------------------"
       << G4endl;
    }

    G4cout
           << " Cumulated dose per run, in the cell : "
           << G4BestUnit(doseC,"Dose") << "+- " << G4BestUnit(rmsDoseC,"Dose")
           << G4endl
           << "------------------------------------------------------------"
        << G4endl;
        G4cout
           << " Cumulated dose per run, in nucleus : "
           << G4BestUnit(doseN,"Dose") << "+- " << G4BestUnit(rmsDoseN,"Dose")
           << G4endl
           << "------------------------------------------------------------"
        << G4endl;
}

void MyRunAction::AddTotEdepC(G4double fEdepC)
{
  fTotEdepC  += fEdepC;
  fTotEdepC2 += fEdepC*fEdepC;
}

void MyRunAction::AddTotEdepN(G4double fEdepN)
{
  fTotEdepN  += fEdepN;
  fTotEdepN2 += fEdepN*fEdepN;
}
