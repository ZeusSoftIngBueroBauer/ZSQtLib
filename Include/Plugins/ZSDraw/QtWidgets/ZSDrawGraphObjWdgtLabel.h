/*******************************************************************************

Copyright 2004 - 2020 by ZeusSoft, Ing. Buero Bauer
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

#ifndef ZSDraw_GraphObjWdgtLabel_h
#define ZSDraw_GraphObjWdgtLabel_h

#include "ZSDrawGraphObjWdgt.h"
#include "ZSDraw/Drawing/ZSDrawingScene.h"

class QLabel;

namespace ZS::Draw::Plugins::QtWidgets
{
//******************************************************************************
class CGraphObjWdgtLabel : public CGraphObjWdgt
//******************************************************************************
{
public: // class methods
    static QString NameSpace() { return "ZS::Draw::Plugins::QtWidgets"; }
    static QString ClassName() { return "CGraphObjWdgtLabel"; }
    static QString TypeName() { return "Label"; }
    static QString NamePrefix() { return "Lbl"; }
public: // type definitions and constants
    static CPhysValSize initialSize(ZS::Draw::CDrawingScene* i_pDrawingScene) {
        CPhysValSize physValSize(*i_pDrawingScene);
        if (i_pDrawingScene->drawingSize().dimensionUnit() == EScaleDimensionUnit::Pixels) {
            physValSize.setWidth(ZS::PhysVal::CPhysVal(24.0, Units.Length.px));
            physValSize.setHeight(ZS::PhysVal::CPhysVal(24.0, Units.Length.px));
        }
        else {
            physValSize.setWidth(ZS::PhysVal::CPhysVal(5.0, Units.Length.mm));
            physValSize.setHeight(ZS::PhysVal::CPhysVal(5.0, Units.Length.mm));
        }
        return physValSize;
    }
public: // ctors and dtor
    CGraphObjWdgtLabel(CDrawingScene* i_pDrawingScene, const QString& i_strObjName = "");
    virtual ~CGraphObjWdgtLabel();
public: // must overridables of base class CIdxTreeEntry
    CIdxTreeEntry* clone() const override;
public: // class members
    /*!< Needed to set an initial unique name when creating a new instance.
         Incremented by the ctor but not decremented by the dtor.
         Used to create a unique name for newly created objects of this type.
         public, so that the test can reset the instance counter to 0. */
    static qint64 s_iInstCount;
protected: // instance members
    QLabel* m_pLabel = nullptr;

}; // class CGraphObjWdgtLabel

} // namespace ZS::Draw::Plugins::QtWidgets

#endif // #ifndef ZSDraw_GraphObjWdgtLabel_h
