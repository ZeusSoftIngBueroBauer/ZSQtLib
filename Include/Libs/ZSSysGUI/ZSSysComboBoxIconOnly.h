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

#ifndef ZSSysGUI_ComboBoxIconOnly_h
#define ZSSysGUI_ComboBoxIconOnly_h

#include "ZSSysGUI/ZSSysGUIDllMain.h"

#include <QtWidgets/qcombobox.h>

namespace ZS::System::GUI
{
//******************************************************************************
/*! @brief Combo box which only shows the icon of the currently selected item
           while the combo box is closed.

    The text of the current item is only shown within the pull down menu of
    the combo box. This is achieved by overriding paintEvent() and clearing
    the current text in the QStyleOptionComboBox used to paint the combo box
    before it is drawn, so the style does not reserve or render any space for
    the text while the combo box is closed.

    In addition sizeHint() and minimumSizeHint() are overridden to reduce the
    width of the closed combo box to the size needed to display the icon (plus
    the drop down arrow and the frame), ignoring the width which would
    otherwise be reserved for the longest item text. The width of the pull
    down list itself is not affected by this and is still calculated by Qt
    based on the width needed to display the text of the items contained in
    the list.

    This combo box is useful for toolbars where the combo box should not take
    more horizontal space than necessary and the icons of the items are
    self-explanatory (e.g. combo boxes used to select an action like
    "move to front" or "move to top").

    @note As the text of the current item is not shown while the combo box is
          closed, each item added to the combo box should be given a
          meaningful icon via QComboBox::addItem so the user can still
          recognize the currently selected item.
*/
class ZSSYSGUIDLL_API CComboBoxIconOnly : public QComboBox
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::System::GUI"; }
    static QString ClassName() { return "CComboBoxIconOnly"; }
public: // ctors and dtor
    CComboBoxIconOnly(QWidget* i_pWdgtParent = nullptr);
    ~CComboBoxIconOnly() override;
public: // overridables of base class QWidget
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;
protected: // overridables of base class QWidget
    void paintEvent(QPaintEvent* i_pEv) override;

}; // class CComboBoxIconOnly

} // namespace ZS::System::GUI

#endif // #ifndef ZSSysGUI_ComboBoxIconOnly_h