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

#ifndef ZSDraw_GraphObjElectricityTransistor_h
#define ZSDraw_GraphObjElectricityTransistor_h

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
class CGraphObjTransistor : public CGraphObjElectricity
/*
          NPN Transistor          PNP Transistor
              CnctPt2 C                CnctPt2 C
                      X                        X
                     /                        /
                   /                        /
        CnctPt1  /               CnctPt1  /
        B X----|                 B X----|
                 \  |                     \ ____
               ____\|                      |\
                     \                     |  \
                      X                        X
              CnctPt3 E                CnctPt3 E
*******************************************************************************/
{
public: // class methods
    static QString ClassName() { return "CGraphObjTransistor"; }
    static QString TypeName() { return "Transistor"; }
    static QString NamePrefix() { return "T"; }
public: // type definitions and constants
    static CPhysValSize initialSize(ZS::Draw::CDrawingScene* i_pDrawingScene) {
        CPhysValSize physValSize(*i_pDrawingScene);
        if (i_pDrawingScene->drawingSize().dimensionUnit() == EScaleDimensionUnit::Pixels) {
            physValSize.setWidth(ZS::PhysVal::CPhysVal(42.0, Units.Length.px));
            physValSize.setHeight(ZS::PhysVal::CPhysVal(48.0, Units.Length.px));
        }
        else {
            physValSize.setWidth(ZS::PhysVal::CPhysVal(8.0, Units.Length.mm));
            physValSize.setHeight(ZS::PhysVal::CPhysVal(10.0, Units.Length.mm));
        }
        return physValSize;
    }
public: // type definitions and constants
    typedef enum {
        EDopingTypeNPN = 0,
        EDopingTypePNP = 1,
        EDopingTypeCount,
        EDopingTypeUndefined
    }   EDopingType;
    static QString dopingType2Str( int i_type );
    static EDopingType str2DopingType( const QString& i_str );
public: // ctors and dtor
    CGraphObjTransistor(
        CDrawingScene* i_pDrawingScene,
        EDopingType i_dopingType = EDopingTypeNPN,
        const QString& i_strObjName = "");
    virtual ~CGraphObjTransistor();
public: // must overridables of base class CIdxTreeEntry
    CIdxTreeEntry* clone() const override;
public: // instance methods
    EDopingType getDopingType() const { return m_dopingType; }
    QString getDopingTypeAsString() const { return dopingType2Str(m_dopingType); }
    void setDopingType( EDopingType i_type );
public: // instance methods
    void showDopingType( ESelectionPoint i_selPtPos = ESelectionPoint::BottomCenter );
    void hideDopingType();
    bool isDopingTypeVisible( ESelectionPoint i_selPtPos = ESelectionPoint::BottomCenter ) const;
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
    CGraphObjEllipse* m_pGraphObjEllipseBody = nullptr;
    CGraphObjLine* m_pGraphObjLineBase = nullptr;
    CGraphObjLine* m_pGraphObjLineBaseUp = nullptr;
    CGraphObjLine* m_pGraphObjLineBaseDown = nullptr;
    CGraphObjLine* m_pGraphObjLineCnctPt1 = nullptr;
    CGraphObjLine* m_pGraphObjLineCnctPt2 = nullptr;
    CGraphObjLine* m_pGraphObjLineCnctPt3 = nullptr;
    CGraphObjConnectionPoint* m_pGraphObjCnctPt1 = nullptr;
    CGraphObjConnectionPoint* m_pGraphObjCnctPt2 = nullptr;
    CGraphObjConnectionPoint* m_pGraphObjCnctPt3 = nullptr;
    EDopingType m_dopingType = EDopingTypeNPN;

}; // class CGraphObjTransistor

} // namespace Plugins::Electricity

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_GraphObjElectricityTransistor_h
