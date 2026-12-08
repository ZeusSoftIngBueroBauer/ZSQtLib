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

#include "ZSSysGUI/ZSSysComboBoxIconOnly.h"
#include "ZSSys/ZSSysErrResult.h"
#include "ZSSys/ZSSysException.h"

#include <QtWidgets/qstyleoption.h>
#include <QtWidgets/qstylepainter.h>

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::System::GUI;


/*******************************************************************************
class CComboBoxIconOnly : public QComboBox
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CComboBoxIconOnly::CComboBoxIconOnly( QWidget* i_pWdgtParent ) :
//------------------------------------------------------------------------------
    QComboBox(i_pWdgtParent)
{
}

//------------------------------------------------------------------------------
CComboBoxIconOnly::~CComboBoxIconOnly()
//------------------------------------------------------------------------------
{
}

/*==============================================================================
protected: // overridables of base class QWidget
==============================================================================*/

//------------------------------------------------------------------------------
void CComboBoxIconOnly::paintEvent( QPaintEvent* /*i_pEv*/ )
//------------------------------------------------------------------------------
{
    QStylePainter painter(this);
    painter.setPen(palette().color(QPalette::Text));

    QStyleOptionComboBox styleOption;
    initStyleOption(&styleOption);
    styleOption.currentText.clear();

    painter.drawComplexControl(QStyle::CC_ComboBox, styleOption);
    painter.drawControl(QStyle::CE_ComboBoxLabel, styleOption);
}
