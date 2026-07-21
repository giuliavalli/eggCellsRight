#include "detector.hh"

MySensitiveCell::MySensitiveCell(G4String name) : G4VSensitiveDetector(name)
{}

MySensitiveCell::~MySensitiveCell()
{}

G4bool MySensitiveCell::ProcessHits(G4Step *aStep, G4TouchableHistory *ROhist)
{
    return true;
}
