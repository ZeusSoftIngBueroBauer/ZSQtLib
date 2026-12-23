/*******************************************************************************

Copyright 2004 - 2023 by ZeusSoft, Ing. Buero Bauer
                         Gewerbepark 28
                         D-83670 Bad Heilbrunn
                         Tel: 0049 8046 9488
                         www.zeussoft.de
                         E-Mail: mailbox@zeussoft.de

--------------------------------------------------------------------------------

Content: This file is part of the ZSQtLib.

This file may be used with no license restrictions for your needs. But it is not
allowed to resell any modules of the ZSQtLib veiling the original developer of
the modules. Therefore the copyright link to ZeusSoft, Ing. Buero Bauer must not
be removed from the header of the source code modules.

ZeusSoft, Ing. Buero Bauer provides the source code as is without any guarantee
that the code is written without faults.

ZeusSoft, Ing. Buero Bauer does not assume any liability for any damages which
may result in using the software modules.

*******************************************************************************/

#ifndef ZSPhysVal_UnitsIdxTree_h
#define ZSPhysVal_UnitsIdxTree_h

#include <QtCore/qobject.h>
#include <QtCore/qstring.h>
#include <QtCore/qhash.h>

#include "ZSPhysVal/ZSPhysValDllMain.h"
#include "ZSSys/ZSSysIdxTree.h"

namespace ZS::PhysVal
{
class CUnitsTreeEntryGrpScienceField;
class CUnitsTreeEntryGrpBase;
class CUnitsTreeEntryGrpPhysUnits;
class CUnitsTreeEntryUnitBase;
class CUnitsTreeEntryPhysUnit;
class CUnitsTreeEntryUnitRatio;
class CUnitsTreeEntryUnitQuantity;

//******************************************************************************
class ZSPHYSVALDLL_API CUnitsIdxTree : public ZS::System::CIdxTree
//******************************************************************************
{
public: // class methods
    static QString NameSpace() { return "ZS::PhysVal"; }
    static QString ClassName() { return "CUnitsIdxTree"; }
public: // class methods
    static CUnitsIdxTree* CreateInstance();
    static CUnitsIdxTree* GetInstance();
    static int ReleaseInstance();
public: // ctors and dtor
    CUnitsIdxTree(ZS::System::CIdxTreeEntry* i_pRootTreeEntry = nullptr);
    CUnitsIdxTree(const CUnitsIdxTree& i_other);
    ~CUnitsIdxTree();
public: // must overridables of base class CIdxTree
    ZS::System::CIdxTree* clone(bool i_bIncludeChilds = false) const override;
    ZS::System::CIdxTreeEntry* createBranch(const QString& i_strName) const override;
    ZS::System::CIdxTreeEntry* createLeave(const QString& i_strName) const override;
public: // instance methods
    CUnitsTreeEntryGrpBase* findUnitGrp( const QString& i_strUniqueName );
    CUnitsTreeEntryGrpScienceField* findPhysScienceField( const QString& i_strUniqueName );
    CUnitsTreeEntryGrpPhysUnits* findPhysUnitsGroup( const QString& i_strUniqueName );
public: // instance methods
    CUnitsTreeEntryUnitBase* findUnit( const QString& i_strUniqueName );
    CUnitsTreeEntryUnitBase* findUnit( const QString& i_strGrpPath, const QString& i_strSymbolOrName );
    CUnitsTreeEntryPhysUnit* findPhysUnit( const QString& i_strUniqueName );
    CUnitsTreeEntryPhysUnit* findPhysUnit( const QString& i_strGrpPath, const QString& i_strSymbolOrName );
    CUnitsTreeEntryUnitRatio* findUnitRatio( const QString& i_strUniqueName );
    CUnitsTreeEntryUnitRatio* findUnitRatio( const QString& i_strGrpPath, const QString& i_strSymbolOrName );
    CUnitsTreeEntryUnitQuantity* findUnitQuantity( const QString& i_strUniqueName );
    CUnitsTreeEntryUnitQuantity* findUnitQuantity( const QString& i_strGrpPath, const QString& i_strSymbolOrName );
protected: // reference counter
    int getRefCount() const;
    int incrementRefCount();
    int decrementRefCount();
protected: // class members
    /*!< Singleton class. */
    static CUnitsIdxTree* s_pTheInst;
protected: // instance members
    /*!< Reference counter for createInstance and releaseInstance. */
    int m_iRefCount = 0;

}; // class CUnitsIdxTree

} // namespace ZS::System

#endif // #ifndef ZSPhysVal_UnitsIdxTree_h
