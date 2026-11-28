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

#ifndef ZSDraw_GraphObjElectricityCapacitor_h
#define ZSDraw_GraphObjElectricityCapacitor_h

#include "ZSDrawGraphObjElectricity.h"
#include "ZSDraw/Drawing/ZSDrawingScene.h"

namespace ZS::Draw
{
class CGraphObjLine;
class CGraphObjRect;
class CGraphObjConnectionPoint;

namespace Plugins::Electricity
{
//******************************************************************************
class CGraphObjCapacitor : public CGraphObjElectricity
/*
                  Plates
                    |D|
              Wire1 |i| Wire2
    CnctPt1 X-------|e|-------X CnctPt2
                    |l|
                    |e|
*******************************************************************************/
{
public: // class methods
    /*! Returns the class name. */
    static QString ClassName() { return "CGraphObjCapacitor"; }
public: // type definitions and constants
    static CPhysValRect initialSize(ZS::Draw::CDrawingScene* i_pDrawingScene) {
        CPhysValSize physValSize(*i_pDrawingScene);
        if (i_pDrawingScene->drawingSize().dimensionUnit() == EScaleDimensionUnit::Pixels) {
            physValSize.setWidth(ZS::PhysVal::CPhysVal(60.0, Units.Length.px));
            physValSize.setHeight(ZS::PhysVal::CPhysVal(10.0, Units.Length.px));
        }
        else {
            physValSize.setWidth(ZS::PhysVal::CPhysVal(12.0, Units.Length.mm));
            physValSize.setHeight(ZS::PhysVal::CPhysVal(3.0, Units.Length.mm));
        }
        CPhysValPoint physValPointCenter(*i_pDrawingScene);
        physValPointCenter.setX(physValSize.width().getVal() / 2.0);
        physValPointCenter.setY(physValSize.height().getVal() / 2.0);
        CPhysValRect physValRect(*i_pDrawingScene);
        physValRect.setSize(physValSize);
        physValRect.setCenter(physValPointCenter);
        return physValRect;
    }
public: // ctors and dtor
    CGraphObjCapacitor(CDrawingScene* i_pDrawingScene, const QString& i_strObjName = "");
    virtual ~CGraphObjCapacitor();
public: // instance methods
    double getCapacitance() const { return m_fCapacitance_F; }
    void setCapacitance( double i_fCapacitance_F );
public: // instance methods
    void showCapacitance( ESelectionPoint i_selPtPos = ESelectionPoint::BottomCenter );
    void hideCapacitance();
    bool isCapacitanceVisible( ESelectionPoint i_selPtPos = ESelectionPoint::BottomCenter ) const;
public: // must overridables of base class CGraphObj
    virtual CGraphObj* clone() override;
public: // overridables of base class CGraphObj
    virtual void openFormatGraphObjsDialog() override;
public: // overridables of base class CGraphObj
    virtual void onDrawSettingsChanged(const CDrawSettings& i_drawSettingsOld) override;
protected: // overridables of base class CGraphObj
    //virtual void updateToolTip() override;
public: // class members
    /*!< Needed to set an initial unique name when creating a new instance.
         Incremented by the ctor but not decremented by the dtor.
         Used to create a unique name for newly created objects of this type.
         public, so that the test can reset the instance counter to 0. */
    static qint64 s_iInstCount;
protected: // instance members
    CGraphObjRect* m_pGraphObjRectDielectric = nullptr;
    CGraphObjLine* m_pGraphObjLinePlate1 = nullptr;
    CGraphObjLine* m_pGraphObjLinePlate2 = nullptr;
    CGraphObjLine* m_pGraphObjLineWire1 = nullptr;
    CGraphObjLine* m_pGraphObjLineWire2 = nullptr;
    CGraphObjConnectionPoint* m_pGraphObjCnctPt1 = nullptr;
    CGraphObjConnectionPoint* m_pGraphObjCnctPt2 = nullptr;
    double m_fCapacitance_F = 1.0; // Farad = C/V = Coulomb/Volt

}; // class CGraphObjCapacitor

} // namespace Plugins::Electricity

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_GraphObjElectricityCapacitor_h
