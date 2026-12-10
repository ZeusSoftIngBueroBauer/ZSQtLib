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

#ifndef ZSDraw_GraphObjsPropertiesWdgtStack_h
#define ZSDraw_GraphObjsPropertiesWdgtStack_h

#include "ZSDraw/Common/ZSDrawCommon.h"

#include <QtWidgets/qwidget.h>

class QLineEdit;
class QScrollArea;
class QSettings;
class QHBoxLayout;
class QVBoxLayout;

namespace ZS::System
{
class CIdxTree;
class CIdxTreeEntry;
class CTrcAdminObj;
}

namespace ZS::Draw
{
class CDrawingView;
class CTreeViewGraphObjs;
class CWdgtGraphObjPropertiesAbstract;

//******************************************************************************
/*! @brief Widget stack showing the properties widget matching the type of the
           currently selected graphical object (or the drawing view itself if
           nothing is selected).

    Depending on the key of the tree entry (graphical object) passed to
    `setTreeEntry`, the corresponding properties widget (e.g. for lines,
    rectangles, ellipses, text, groups, connection points or connection lines)
    is created and shown within a scroll area. If the previously shown
    properties widget contains unsaved changes, the user is asked whether to
    resume editing, apply or discard the changes before switching to the new
    properties widget.
*/
class ZSDRAWDLL_API CWdgtStackGraphObjsProperties : public QWidget
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::Draw"; }
    static QString ClassName() { return "CWdgtStackGraphObjsProperties"; }
public: // ctors and dtor
    CWdgtStackGraphObjsProperties(CDrawingView* i_pDrawingView);
    virtual ~CWdgtStackGraphObjsProperties();
public: // instance methods
    bool setTreeEntry(const QString& i_strKeyInTree);
protected: // instance methods
    CWdgtGraphObjPropertiesAbstract* createGraphObjPropertiesWidget(const QString& i_strGraphObjType) const;
protected slots: // overridables
    void onIdxTreeAboutToBeDestroyed();
protected: // instance members
    /*! Drawing view whose graphical objects' properties are shown by this widget stack. */
    CDrawingView* m_pDrawingView = nullptr;
    /*! Index tree containing the graphical objects of the drawing scene.
        Set to nullptr once the index tree is about to be destroyed. */
    ZS::System::CIdxTree* m_pIdxTree = nullptr;
    /*! Key of the tree entry (graphical object or drawing view) whose properties should be shown.
        If the properties of the drawing view have to be changed, the key of the root entry has to be provided. */
    QString m_strKeyInTree;
    /*! Pointer to the tree entry currently shown and edited.
        This could either be the root entry in which case the drawing view (drawing size) properties
        are edited or an entry for a graphical object. */
    ZS::System::CIdxTreeEntry* m_pTreeEntry = nullptr;
    /*! Vertical layout of this widget containing the scroll area with the properties widget. */
    QVBoxLayout* m_pLyt = nullptr;
    /*! Scroll area containing the properties widget matching the currently selected graphical object's type. */
    QScrollArea* m_pScrollArea = nullptr;
    /*! Trace admin object for method tracing. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObj = nullptr;

}; // class CWdgtStackGraphObjsProperties

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_GraphObjsPropertiesWdgtStack_h
