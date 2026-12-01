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

#ifndef ZSDraw_GraphObjElectricity_h
#define ZSDraw_GraphObjElectricity_h

#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjGroup.h"

namespace ZS::Draw::Plugins::Electricity
{
//******************************************************************************
class CGraphObjElectricity : public CGraphObjGroup
//******************************************************************************
{
public: // class methods
    static QString NameSpace() { return "ZS::Draw::Plugins::Electricity"; }
    static QString ClassName() { return "CGraphObjElectricity"; }
    static QString factoryGroupName() { return "Electricity"; }
protected: // class Methods
    static QString TrcAdminNameSpace() { return "ZS::Draw::Drawing::GraphObjs::Plugins::Electricity"; }
protected: // ctor
    CGraphObjElectricity(
        CDrawingScene* i_pDrawingScene,
        const QString& i_strType,
        const QString& i_strObjName);
public: // dtor
    virtual ~CGraphObjElectricity();

}; // class CGraphObjElectricity

} // namespace ZS::Draw::Plugins::Electricity

#endif // #ifndef ZSDraw_GraphObjElectricity_h
