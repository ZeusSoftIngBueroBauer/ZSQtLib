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

#ifndef ZSDraw_GraphObjElectricityDiode_h
#define ZSDraw_GraphObjElectricityDiode_h

#include "ZSDrawGraphObjElectricity.h"
#include "ZSDraw/Drawing/ZSDrawingScene.h"

namespace ZS::Draw
{
class CGraphObjLine;
class CGraphObjPolygon;
class CGraphObjConnectionPoint;

namespace Plugins::Electricity
{
//******************************************************************************
class CGraphObjDiode : public CGraphObjElectricity
/*
    CnctPt1  Body     CnctPt2
            +     |
            |  +  |
       X----|    +----X
            |  +  |
            +     |
*******************************************************************************/
{
public: // class methods
    /*! Returns the class name. */
    static QString ClassName() { return "CGraphObjDiode"; }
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
    CGraphObjDiode(CDrawingScene* i_pDrawingScene, const QString& i_strObjName = "");
    virtual ~CGraphObjDiode();
public: // instance methods
    double getCutOffVoltage() const { return m_fCutOffVoltage_V; }
    void setCutOffVoltage( double i_fCutOffVoltage_V );
public: // instance methods
    void showCutOffVoltage( ESelectionPoint i_selPtPos = ESelectionPoint::BottomCenter );
    void hideCutOffVoltage();
    bool isCutOffVoltageVisible( ESelectionPoint i_selPtPos = ESelectionPoint::BottomCenter ) const;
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
    CGraphObjLine*            m_pLinCnct;
    CGraphObjPolygon*         m_pPlgBody;
    CGraphObjLine*            m_pLinBody;
    CGraphObjConnectionPoint* m_pCnctPt1;
    CGraphObjConnectionPoint* m_pCnctPt2;
    double                    m_fCutOffVoltage_V;

}; // class CGraphObjDiode

} // namespace Plugins::Electricity

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_GraphObjElectricityDiode_h
