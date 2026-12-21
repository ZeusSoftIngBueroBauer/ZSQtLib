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

#ifndef ZSDraw_GraphObjElectricityVoltageSource_h
#define ZSDraw_GraphObjElectricityVoltageSource_h

#include "ZSDrawGraphObjElectricity.h"
#include "ZSDraw/Drawing/ZSDrawingScene.h"

namespace ZS::Draw
{
class CGraphObjEllipse;
class CGraphObjLine;
class CGraphObjConnectionPoint;

namespace Plugins::Electricity
{
//******************************************************************************
class CGraphObjVoltageSource : public CGraphObjElectricity
/*
                  Body
                   ---
           Wire1 /     \ Wire2
    CnctPt1 X---+ -   + |---X CnctPt2
                 \     /
                   ---
*******************************************************************************/
{
public: // class methods
    static QString ClassName() { return "CGraphObjVoltageSource"; }
    static QString TypeName() { return "VoltageSource"; }
    static QString NamePrefix() { return "V"; }
public: // type definitions and constants
    static CPhysValSize initialSize(ZS::Draw::CDrawingScene* i_pDrawingScene) {
        CPhysValSize physValSize(*i_pDrawingScene);
        if (i_pDrawingScene->drawingSize().dimensionUnit() == EScaleDimensionUnit::Pixels) {
            physValSize.setWidth(ZS::PhysVal::CPhysVal(36.0, Units.Length.px));
            physValSize.setHeight(ZS::PhysVal::CPhysVal(16.0, Units.Length.px));
        }
        else {
            physValSize.setWidth(ZS::PhysVal::CPhysVal(7.0, Units.Length.mm));
            physValSize.setHeight(ZS::PhysVal::CPhysVal(3.0, Units.Length.mm));
        }
        return physValSize;
    }
public: // ctors and dtor
    CGraphObjVoltageSource(CDrawingScene* i_pDrawingScene, const QString& i_strObjName = "");
    virtual ~CGraphObjVoltageSource();
public: // must overridables of base class CIdxTreeEntry
    CIdxTreeEntry* clone() const override;
public: // instance methods
    double getVoltage() const { return m_fVoltage_V; }
    void setVoltage( double i_fVoltage_V );
public: // instance methods
    void showVoltage( ESelectionPoint i_selPtPos = ESelectionPoint::BottomCenter );
    void hideVoltage();
    bool isVoltageVisible( ESelectionPoint i_selPtPos = ESelectionPoint::BottomCenter ) const;
public: // overridables of base class CGraphObj
    virtual void openFormatGraphObjsDialog() override;
public: // overridables of base class CGraphObj
    virtual void onDrawSettingsChanged(const CDrawSettings& i_drawSettingsOld) override;
public: // class members
    /*!< Needed to set an initial unique name when creating a new instance.
         Incremented by the ctor but not decremented by the dtor.
         Used to create a unique name for newly created objects of this type.
         public, so that the test can reset the instance counter to 0. */
    static qint64 s_iInstCount;
protected: // instance members
    CGraphObjEllipse* m_pGraphObjEllipseBody = nullptr;
    CGraphObjLine* m_pGraphObjLineSignMinus = nullptr;
    CGraphObjLine* m_pGraphObjLineSignPlusHorizontal = nullptr;
    CGraphObjLine* m_pGraphObjLineSignPlusVertical = nullptr;
    CGraphObjLine* m_pGraphObjLineWire1 = nullptr;
    CGraphObjLine* m_pGraphObjLineWire2 = nullptr;
    CGraphObjConnectionPoint* m_pGraphObjCnctPt1 = nullptr;
    CGraphObjConnectionPoint* m_pGraphObjCnctPt2 = nullptr;
    double m_fVoltage_V = 1.0;

}; // class CGraphObjVoltageSource

} // namespace Plugins::Electricity

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_GraphObjElectricityVoltageSource_h
