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

#ifndef ZSSysGUI_ThreadSafeIdxTreeModelEntry_h
#define ZSSysGUI_ThreadSafeIdxTreeModelEntry_h

#include "ZSSysGUI/ZSSysGUIDllMain.h"
#include "ZSSys/ZSSysIdxTreeEntry.h"

namespace ZS::System
{
class CIdxTreeEntry;
}

namespace ZS::System::GUI
{
//******************************************************************************
class ZSSYSGUIDLL_API CThreadSafeIdxTreeModelEntry : public CIdxTreeEntry
/* The index of the child entries (returned by methods as "at", "indexOf"
 * operator [], ..) depend on the selected sort order.
*******************************************************************************/
{
    friend class CThreadSafeIdxTreeModel;
public: // class methods
    static QString NameSpace() { return "ZS::System::GUI"; }
    static QString ClassName() { return "CThreadSafeIdxTreeModelEntry"; }
public: // ctors and dtor
    CThreadSafeIdxTreeModelEntry(CIdxTreeEntry* i_pTreeEntry);
    CThreadSafeIdxTreeModelEntry(const CThreadSafeIdxTreeModelEntry& i_other);
    virtual ~CThreadSafeIdxTreeModelEntry();
public: // instance methods
    CIdxTreeEntry* getIdxTreeEntry() const;
public: // overridable instance methods
    CIdxTreeEntry* clone() const override;
public: // instance methods
    void setIsSelected(bool i_bIsSelected);
    bool isSelected() const { return m_bIsSelected; }
public: // instance methods
    void setIsExpanded(bool i_bIsExpanded);
    bool isExpanded() const { return m_bIsExpanded; }
protected: // instance members
    bool m_bIsSelected = false;
    bool m_bIsExpanded = false;

}; // class CThreadSafeIdxTreeModelEntry

} // namespace ZS::System::GUI

#endif // #ifndef ZSSysGUI_ThreadSafeIdxTreeModelEntry_h
