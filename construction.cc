#include "construction.hh"
#include "G4RotationMatrix.hh"
#include "G4Transform3D.hh"
#include "G4RegionStore.hh"
#include "G4PhysicalVolumeStore.hh"
#include "G4GeometryManager.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SolidStore.hh"
#include "G4Threading.hh"
#include "G4VisAttributes.hh"



#include <cmath>


MyCellConstruction::MyCellConstruction()
{
    G4cout << "Checkpoint: Entra nel costruttore" << G4endl;
    
    inner_radius = 0*um;
    phis = 0*degree;
    delta_phi = 360*degree;
    thetas = 0*degree;
    delta_theta = 90*degree;
    
    fMessengerWorld = new G4GenericMessenger(this, "/world/", "world construction");
    fMessengerRadius = new G4GenericMessenger(this, "/wedge/", "wedge construction");
    fMessengerNucleus = new G4GenericMessenger(this, "/nucleus/", "nucleus construction");
    fMessengerCylinder = new G4GenericMessenger(this, "/cylinder/", "cylinder construction");
    
    // first argument is the object to which it refers, this class
    // the slashes in the folder argument are mandatory
    // third argument is help text
    
    fMessengerRadius->DeclareProperty("exist", radiusExist, "true or false");
    fMessengerNucleus->DeclareProperty("exist", radiusNucleusExist, "true or false");
    
    // define our command
    // first argument is the name of the command
    // second argument is a variable
    // third argument is help text

    fMessengerWorld->DeclarePropertyWithUnit("side", "um", side, "side of the world's box");
    fMessengerRadius->DeclarePropertyWithUnit("radius", "um", outer_radius, "radius of the wedge");
    fMessengerNucleus->DeclarePropertyWithUnit("radius", "um", r_nucleus, "radius of the nucleus");
    fMessengerCylinder->DeclarePropertyWithUnit("radius", "um", r_cylinder, "radius of the cylinder");
    fMessengerCylinder->DeclarePropertyWithUnit("height", "um", height_cylinder, "radius of the cylinder");
        
    DefineMaterials();
}

MyCellConstruction::~MyCellConstruction()
{
    delete fMessengerWorld;
    delete fMessengerRadius;
    delete fMessengerNucleus;
    delete fMessengerCylinder;
}

void MyCellConstruction::DefineMaterials()
{
    G4NistManager *nist = G4NistManager::Instance();
    
    //Plastic: polistirene (1 mm di spessore)
    polystyrene = nist->FindOrBuildMaterial("G4_POLYSTYRENE");
    
    //Acciao: G4stainlesssteel (5 mm di spessore)
    steel = nist->FindOrBuildMaterial("G4_STAINLESS-STEEL");

    G4double z, a, densityWater;
    G4String name, symbol;
    G4int ncomponents, natoms;
    
    //Water
    a = 1.01*g/mole;
    elH  = new G4Element(name="Hydrogen", symbol="H", z= 1., a);

    a = 16.00*g/mole;
    elO  = new G4Element(name="Oxygen"  , symbol="O", z= 8., a);
    
    a = 12.01*g/mole;
    elC  = new G4Element(name="Carbon"  , symbol="C", z= 6., a);

    densityWater = 1.000*g/cm3;
    H2O = new G4Material(name="Water",densityWater,ncomponents=2);
    H2O->AddElement(elH, natoms=2);
    H2O->AddElement(elO, natoms=1);
    
    worldMat = H2O;
    
    G4double energy[2] = {1.239841939*eV/0.9, 1.239841939*eV/0.2};
    G4double rindexWorld[2]={1.0, 1.0};
    
    G4MaterialPropertiesTable *mptWorld = new G4MaterialPropertiesTable();
    
    mptWorld->AddProperty("RINDEX", energy, rindexWorld, 2);
    
    worldMat->SetMaterialPropertiesTable(mptWorld);
}

void MyCellConstruction::ConstructEnvironment()
{
    const double pi = 3.14159265358979323846;

    solidEmiSphere = new G4Sphere("solidEmiSphere", 0*mm, r_cylinder, 0*degree, 180*degree, 0*degree, 360*degree);
    
    solidTube = new G4Tubs("solidTube", 0*mm, r_cylinder, height_cylinder/2, 0*degree, 360*degree);
    
    solidPlastic = new G4Box("solidPlastic", r_cylinder, r_cylinder, 0.5*mm);
    
    solidSteel = new G4Box("solidSteel", r_cylinder, r_cylinder, 2.5*mm);
    
    logicEmiSphere = new G4LogicalVolume(solidEmiSphere, H2O, "logicEmiSphere");
    
    logicTube = new G4LogicalVolume(solidTube, H2O, "logicTube");
    
    double volume_cylinder = 2 * height_cylinder * pi * r_cylinder * r_cylinder;
    
    G4cout << "Volume cylinder = " << volume_cylinder/mm << G4endl;
    
    logicPlastic = new G4LogicalVolume(solidPlastic, polystyrene, "logicPlastic");
    
    logicSteel = new G4LogicalVolume(solidSteel, steel, "logicSteel");
    
    G4RotationMatrix xRot = G4RotationMatrix();
    xRot.rotateX(90*deg); // Rotates 90 degrees
    G4RotationMatrix yRot = G4RotationMatrix();
    yRot.rotateY(90*deg); // Rotates 90 degrees
    
    G4ThreeVector posSphere(0, 0, height_cylinder/2);
    G4Transform3D transformSphere = G4Transform3D(xRot, posSphere);
    
    
    physEmiSphere = new G4PVPlacement(transformSphere, logicEmiSphere, "physEmiSphere", logicWorld, false, 0, true);
    
    physTube = new G4PVPlacement(0, G4ThreeVector(0, 0, 0), logicTube, "physTube", logicWorld, false, 0, true);


    G4VisAttributes* tubeVis = new G4VisAttributes(
    G4Colour(0, 1.0, 1.0, 1.0));

    tubeVis->SetForceSolid(true);
    logicTube->SetVisAttributes(tubeVis);

    G4VisAttributes* emiVis = new G4VisAttributes(
    G4Colour(0, 1.0, 1.0, 0.40));

    emiVis->SetForceSolid(true);
    logicEmiSphere->SetVisAttributes(emiVis);

    physPlastic = new G4PVPlacement(0, G4ThreeVector(0,0,-0.5*mm-height_cylinder/2), logicPlastic, "physPlastic", logicWorld, false, 0, true);

    G4VisAttributes* plVis = new G4VisAttributes(
    G4Colour(0.5,0.5,0.5,0.5));

    plVis->SetForceSolid(true);
    logicPlastic->SetVisAttributes(plVis);
    
    physSteel = new G4PVPlacement(0, G4ThreeVector(0,0,-2.5-1.0*mm-height_cylinder/2), logicSteel, "physSteel", logicWorld, false, 0, true);
    G4VisAttributes* stVis = new G4VisAttributes(
    G4Colour(0.5,0.5,0.5,0.7));

    stVis->SetForceSolid(true);
    logicSteel->SetVisAttributes(stVis);
}

void MyCellConstruction::ConstructCell()
{   
    h = 2.4*r_nucleus;
    
    cut = outer_radius - h;

    G4cout << "outer_radius: " << outer_radius/um << " h: " << h/um << " cut: " << cut/um << G4endl; 
    
    G4cout << "MyCellConstruction::ConstructCell()" << G4endl;
    solidSphere = new G4Sphere("solidSphere", inner_radius, outer_radius, phis, delta_phi, thetas, delta_theta);
    
    static int cellIndex = 0;  // contatore statico
        std::ostringstream cellName;
        cellName << "logicSphere_" << cellIndex++;
    
    logicSphere = new G4LogicalVolume(solidSphere, H2O, cellName.str().c_str());
    
    //G4cout << "Checkpoint: Creazione solidBox" << G4endl;
    solidBox = new G4Box("solidBox", outer_radius, outer_radius, cut);
    
    G4RotationMatrix* rot = new G4RotationMatrix;
    rot->rotateY(0*rad);
    
    //G4cout << "Checkpoint: Creazione solidCell" << G4endl;
    solidWedge = new G4SubtractionSolid("solidWedge", solidSphere, solidBox, rot, G4ThreeVector(0., 0.,0.));
    
    //G4cout << "Checkpoint: Creazione logicWedge" << G4endl;
    logicWedge = new G4LogicalVolume(solidWedge, H2O, "logicWedge");
    
    //G4Region* cellRegion = new G4Region("cellRegion");
    //cellRegion -> AddRootLogicalVolume(logicWedge);
    G4RegionStore* regionStore = G4RegionStore::GetInstance();
        G4Region* cellRegion = regionStore->GetRegion("cellRegion");

    if (!cellRegion) {
            // Se la regione non esiste, crea la nuova regione
            cellRegion = new G4Region("cellRegion");
    }

    // Aggiungi il volume logico alla regione
    cellRegion->AddRootLogicalVolume(logicWedge);
    
    fScoringVolume1 = logicWedge;
    
    /*static int cellIndex = outer_radius;  // contatore statico
        std::ostringstream cellName;
        cellName << "physCell_" << cellIndex++;
        
        physCell = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.),
                                      logicWedge, cellName.str().c_str(),
                                      logicWorld, false, 0, true);*/
    
    physCell = new G4PVPlacement(0, G4ThreeVector(0.,0.,-cut-height_cylinder/2), logicWedge, "physCell", logicTube, false, 0, true);
    
    G4cout << G4endl;
    G4cout << "*********" << G4endl;
    G4cout << "Outer radius: " << outer_radius/um << G4endl;
}


void MyCellConstruction::ConstructNucleus()
{
    solidNucleus = new G4Orb("solidNucleus", r_nucleus);
    
    logicNucleus = new G4LogicalVolume(solidNucleus, H2O, "logicNucleus");
    
    fScoringVolume2 = logicNucleus;
    
    physNucleus = new G4PVPlacement(0, G4ThreeVector(0.,0.,cut+r_nucleus), logicNucleus, "physNucleus", logicWedge, false, 0, true);

    G4VisAttributes* nucVis = new G4VisAttributes(
    G4Colour(1.0, 0.4, 0.7, 0.80));

    nucVis->SetForceSolid(true);
    logicNucleus->SetVisAttributes(nucVis);
    
    G4cout << "r_nucleus (um): " << r_nucleus/um << G4endl;
    G4cout << "*********" << G4endl;
    G4cout << G4endl;
}


G4VPhysicalVolume *MyCellConstruction::Construct()
{
    solidWorld = new G4Box("solidWorld", side, side, side);
    
    logicWorld = new G4LogicalVolume(solidWorld, worldMat, "logicWorld");
    
    G4cout << "Checkpoint: Creazione logicWorld" << G4endl;
    
    physWorld = new G4PVPlacement(0,G4ThreeVector(0.,0.,0.), logicWorld, "physWorld", 0, false, 0, true);
    
    ConstructEnvironment();
    G4cout << "Checkpoint: Costruzione Cell" << G4endl;
    ConstructCell();
    G4cout << "Checkpoint: Costruzione Nucleo" << G4endl;
    ConstructNucleus();
    G4cout << "Checkpoint: uscita da Construct()" << G4endl;
    
    // invisible WORLD
    logicWorld->SetVisAttributes(G4VisAttributes::GetInvisible());

    G4VisAttributes* cellVis = new G4VisAttributes(
    G4Colour(0, 1.0, 1.0, 1.0));

    cellVis->SetForceSolid(true);
    logicWedge->SetVisAttributes(cellVis);

    G4VisAttributes* nucVis = new G4VisAttributes(
    G4Colour(0, 1.0, 1.0, 1.0));

    nucVis->SetForceSolid(true);
    logicNucleus->SetVisAttributes(nucVis);
    
    return physWorld;
}


void MyCellConstruction::ConstructSDandField()
{
    //G4cout << "Checkpoint: Entra in ConstructSDandField()" << G4endl;
    MySensitiveCell *sensCell = new MySensitiveCell("SensitiveCell");
    MySensitiveCell *sensNuc = new MySensitiveCell("SensitiveNucleus");

    logicWedge->SetSensitiveDetector(sensCell);
    logicNucleus->SetSensitiveDetector(sensNuc);
    //G4cout << "Checkpoint: Esce da ConstructSDandField()" << G4endl;
}
