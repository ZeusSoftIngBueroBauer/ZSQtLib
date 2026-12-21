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

#ifndef ZSDraw_GraphObjElectricitySwitch_h
#define ZSDraw_GraphObjElectricitySwitch_h

#include "ZSDrawGraphObjElectricity.h"
#include "ZSDraw/Drawing/ZSDrawingScene.h"

namespace ZS::Draw
{
class CGraphObjConnectionPoint;
class CGraphObjLine;

namespace Plugins::Electricity
{
//******************************************************************************
class CGraphObjSwitch : public CGraphObjElectricity
/*
               Closed                          Open
               LineSwitch                      LineSwitch
                                                       ===
                                                    ===
                                                ===
    CnctPt1 X============X CnctPt2   CnctPt1 X==          X CnctPt2

*******************************************************************************/
{
public: // class methods
    /*! Returns the class name. */
    static QString ClassName() { return "CGraphObjSwitch"; }
    static QString TypeName() { return "Switch"; }
    static QString NamePrefix() { return "S"; }
public: // type definitions and constants
    static CPhysValSize initialSize(ZS::Draw::CDrawingScene* i_pDrawingScene) {
        CPhysValSize physValSize(*i_pDrawingScene);
        if (i_pDrawingScene->drawingSize().dimensionUnit() == EScaleDimensionUnit::Pixels) {
            physValSize.setWidth(ZS::PhysVal::CPhysVal(24.0, Units.Length.px));
            physValSize.setHeight(ZS::PhysVal::CPhysVal(10.0, Units.Length.px));
        }
        else {
            physValSize.setWidth(ZS::PhysVal::CPhysVal(5.0, Units.Length.mm));
            physValSize.setHeight(ZS::PhysVal::CPhysVal(2.0, Units.Length.mm));
        }
        return physValSize;
    }
public: // type definitions and constants
    typedef enum {
        EStateOpened = 0,
        EStateClosed = 1,
        EStateCount,
        EStateUndefined
    }   EState;
    static QString state2Str(int i_state);
    static EState str2State(const QString& i_str);
public: // ctors and dtor
    CGraphObjSwitch(
        CDrawingScene* i_pDrawingScene,
        EState i_state = EStateOpened,
        const QString& i_strObjName = "");
    virtual ~CGraphObjSwitch();
public: // must overridables of base class CIdxTreeEntry
    CIdxTreeEntry* clone() const override;
public: // instance methods
    EState getState() const { return m_state; }
    QString getStateAsString() const { return state2Str(m_state); }
    void setState( EState i_state );
    void toggleState();
public: // instance methods
    void showState( ESelectionPoint i_selPtPos = ESelectionPoint::BottomCenter );
    void hideState();
    bool isStateVisible( ESelectionPoint i_selPtPos = ESelectionPoint::BottomCenter ) const;
public: // overridables of base class CGraphObj
    virtual void openFormatGraphObjsDialog() override;
public: // overridables of base class CGraphObj
    virtual void onDrawSettingsChanged(const CDrawSettings& i_drawSettingsOld) override;
protected: // overridables of base class CGraphObjGroup
    virtual void mousePressEvent( QGraphicsSceneMouseEvent* i_pEv ) override;
    virtual void mouseReleaseEvent( QGraphicsSceneMouseEvent* i_pEv ) override;
    virtual void mouseDoubleClickEvent( QGraphicsSceneMouseEvent* i_pEv ) override;
protected: // overridables of base class CGraphObjGroup
    virtual void keyPressEvent( QKeyEvent* i_pEv ) override;
    virtual void keyReleaseEvent( QKeyEvent* i_pEv ) override;
protected: // overridables of base class CGraphObj
    //virtual void updateToolTip() override;
public: // class members
    /*!< Needed to set an initial unique name when creating a new instance.
         Incremented by the ctor but not decremented by the dtor.
         Used to create a unique name for newly created objects of this type.
         public, so that the test can reset the instance counter to 0. */
    static qint64 s_iInstCount;
protected: // instance members
    CGraphObjLine* m_pGraphObjLineSwitch = nullptr;
    CGraphObjConnectionPoint* m_pGraphObjCnctPt1 = nullptr;
    CGraphObjConnectionPoint* m_pGraphObjCnctPt2 = nullptr;
    int m_idxLinSwitchAlignmentTop = -1;
    EState m_state = EStateOpened;

}; // class CGraphObjSwitch

} // namespace Plugins::Electricity

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_GraphObjElectricitySwitch_h
