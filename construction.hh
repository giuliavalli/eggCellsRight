#ifndef CONSTRUCTION_HH
#define CONSTRUCTION_HH

#include "G4SystemOfUnits.hh"
#include "G4LogicalVolume.hh"
#include "G4VPhysicalVolume.hh"
#include "G4VUserDetectorConstruction.hh"
#include "G4Region.hh"
#include "G4Box.hh"
#include "G4Sphere.hh"
#include "G4Orb.hh"
#include "G4Tubs.hh"
#include "G4SubtractionSolid.hh"
#include "G4PVPlacement.hh"
#include "G4NistManager.hh"
#include "G4GenericMessenger.hh"
#include "G4RotationMatrix.hh"
#include "G4Transform3D.hh"

#include "detector.hh"

class MyCellConstruction : public G4VUserDetectorConstruction
{
public:
    MyCellConstruction();
    ~MyCellConstruction();
    
    G4LogicalVolume *GetScoringVolume1() const {return fScoringVolume1;}
    G4LogicalVolume *GetScoringVolume2() const {return fScoringVolume2;}
    
    virtual G4VPhysicalVolume *Construct();
    
private:
    virtual void ConstructSDandField();
    
    G4double xWorld, yWorld, zWorld;
    G4double inner_radius, outer_radius, phis, thetas, delta_phi, delta_theta, side;
    G4double r_nucleus;
    G4double r_cylinder, height_cylinder;
    G4double cut, h;
    G4double density;
    
    G4bool radiusExist, radiusNucleusExist;
    
    G4Box *solidWorld, *solidBox, *solidPlastic, *solidSteel;
    
    G4Sphere *solidSphere, *solidSphereCut, *solidEmiSphere;
    
    G4SubtractionSolid *solidCell, *solidWedge;
    
    G4Orb *solidNucleus, *nucleusCut;
    
    G4Tubs *solidTube;
    
    G4LogicalVolume *logicWorld, *logicWedge, *logicNucleus, *logicEmiSphere, *logicTube, *logicPlastic, *logicSteel, *logicSphere, *fScoringVolume1, *fScoringVolume2;
    
    G4VPhysicalVolume *physWorld, *physCell, *physNucleus, *physEmiSphere, *physTube, *physSteel, *physPlastic;
    
    G4GenericMessenger *fMessengerWorld, *fMessengerRadius, *fMessengerNucleus, *fMessengerCylinder;
    
    G4Material *H2O, *worldMat, *polystyrene, *steel, *prostateTissue;
    G4Element *elH, *elO, *elC;
    
    void DefineMaterials();
    void ConstructEnvironment();
    void ConstructCell();
    void ConstructNucleus();
    
};



#endif
