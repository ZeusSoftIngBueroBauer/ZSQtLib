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

#ifndef ZSDraw_GraphObjElectricityInductor_h
#define ZSDraw_GraphObjElectricityInductor_h

#include "ZSDrawGraphObjElectricity.h"
#include "ZSDraw/Drawing/ZSDrawingScene.h"

namespace ZS::Draw
{
class CGraphObjConnectionPoint;
class CGraphObjLine;
class CGraphObjPolygon;

namespace Plugins::Electricity
{
//******************************************************************************
class CGraphObjInductor : public CGraphObjElectricity
/*
                     Body
                       |       |
                      | |     | |
    CnctPt1 X----|   |   |   |   |----X CnctPt2
                  | |     | |
                   |       |
*******************************************************************************/
{
public: // class methods
    /*! Returns the class name. */
    static QString ClassName() { return "CGraphObjInductor"; }
    static QString TypeName() { return "Inductor"; }
    static QString NamePrefix() { return "L"; }
public: // type definitions and constants
    static CPhysValSize initialSize(ZS::Draw::CDrawingScene* i_pDrawingScene) {
        CPhysValSize physValSize(*i_pDrawingScene);
        if (i_pDrawingScene->drawingSize().dimensionUnit() == EScaleDimensionUnit::Pixels) {
            physValSize.setWidth(ZS::PhysVal::CPhysVal(42.0, Units.Length.px));
            physValSize.setHeight(ZS::PhysVal::CPhysVal(10.0, Units.Length.px));
        }
        else {
            physValSize.setWidth(ZS::PhysVal::CPhysVal(8.0, Units.Length.mm));
            physValSize.setHeight(ZS::PhysVal::CPhysVal(3.0, Units.Length.mm));
        }
        return physValSize;
    }
public: // ctors and dtor
    CGraphObjInductor(CDrawingScene* i_pDrawingScene, const QString& i_strObjName = "");
    virtual ~CGraphObjInductor();
public: // must overridables of base class CIdxTreeEntry
    CIdxTreeEntry* clone() const override;
public: // instance methods
    double getInductance() const { return m_fInductance_H; }
    void setInductance( double i_fInductance_H );
public: // instance methods
    void showInductance( ESelectionPoint i_selPtPos = ESelectionPoint::BottomCenter );
    void hideInductance();
    bool isInductanceVisible( ESelectionPoint i_selPtPos = ESelectionPoint::BottomCenter ) const;
public: // overridables of base class CGraphObj
    virtual void openFormatGraphObjsDialog() override;
    virtual void onDrawSettingsChanged(const CDrawSettings& i_drawSettingsOld) override;
public: // class members
    /*!< Needed to set an initial unique name when creating a new instance.
         Incremented by the ctor but not decremented by the dtor.
         Used to create a unique name for newly created objects of this type.
         public, so that the test can reset the instance counter to 0. */
    static qint64 s_iInstCount;
protected: // instance members
    CGraphObjPolygon* m_pGraphObjPolygonBody = nullptr;
    CGraphObjLine* m_pGraphObjLineWire1 = nullptr;
    CGraphObjLine* m_pGraphObjLineWire2 = nullptr;
    CGraphObjConnectionPoint* m_pGraphObjCnctPt1 = nullptr;
    CGraphObjConnectionPoint* m_pGraphObjCnctPt2 = nullptr;
    double m_fInductance_H = 1.0; // Henries

}; // class CGraphObjInductor

} // namespace Plugins::Electricity

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_GraphObjElectricityInductor_h
