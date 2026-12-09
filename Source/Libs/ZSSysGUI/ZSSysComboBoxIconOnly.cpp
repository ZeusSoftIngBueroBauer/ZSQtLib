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
/*! @brief Constructs the combo box.

    @param [in] i_pWdgtParent
        Parent widget. May be nullptr.
*/
CComboBoxIconOnly::CComboBoxIconOnly( QWidget* i_pWdgtParent ) :
//------------------------------------------------------------------------------
    QComboBox(i_pWdgtParent)
{
}

//------------------------------------------------------------------------------
/*! @brief Destroys the combo box.
*/
CComboBoxIconOnly::~CComboBoxIconOnly()
//------------------------------------------------------------------------------
{
}

/*==============================================================================
public: // overridables of base class QWidget
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Returns the size hint of the combo box reduced to the size needed to
           display only the icon (and the drop down arrow) of the current item.

    The text of the current item is cleared in the style option so that the
    width required for the text is not taken into account. This way the closed
    combo box only takes as much space as needed to show the icon, while the
    pull down list is not affected and still shows the full text of each item
    (the pull down list's width is computed separately by Qt based on the
    content of the view and is always at least as wide as the combo box).
*/
QSize CComboBoxIconOnly::sizeHint() const
//------------------------------------------------------------------------------
{
    QStyleOptionComboBox styleOption;
    initStyleOption(&styleOption);
    styleOption.currentText.clear();

    QSize sizeContent = iconSize();
    QSize sz = style()->sizeFromContents(
        QStyle::CT_ComboBox, &styleOption, sizeContent, this);
    return sz;
}

//------------------------------------------------------------------------------
/*! @brief Returns the minimum size hint of the combo box.

    Simply forwards to sizeHint() as the combo box should never become smaller
    than the space needed to show the icon.
*/
QSize CComboBoxIconOnly::minimumSizeHint() const
//------------------------------------------------------------------------------
{
    return sizeHint();
}

/*==============================================================================
protected: // overridables of base class QWidget
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Paints the combo box, omitting the text of the current item.

    The current text is cleared in the style option passed to the style before
    the combo box frame, background and icon (complex control) as well as the
    label (icon) are drawn. This way the style does not reserve or render any
    space for the text while the combo box is closed. The text of the items is
    still shown within the pull down list as this list is drawn by the view
    assigned to the combo box and is not affected by this method.

    @param i_pEv
        Paint event. Not used.
*/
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
