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

#ifndef ZSApps_TestQuickControls_StylesIdxTree_h
#define ZSApps_TestQuickControls_StylesIdxTree_h

#include "ZSSys/ZSSysIdxTree.h"

namespace ZS::Apps::Test::QuickControls
{
//******************************************************************************
class CStylesIdxTree : public ZS::System::CIdxTree
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::Apps::Test::QuickControls"; }
    static QString ClassName() { return "CStylesIdxTree"; }
public: // ctors and dtor
    CStylesIdxTree(const QString& i_strName = "ZSStyles");
    CStylesIdxTree(const CStylesIdxTree& i_other);
    virtual ~CStylesIdxTree();
public: // must overridables of base class CIdxTree
    CIdxTree* clone(bool i_bIncludeChilds = false) const override;
    ZS::System::CIdxTreeEntry* createBranch(const QString& i_strName) const override;
    ZS::System::CIdxTreeEntry* createLeave(const QString& i_strName) const override;

}; // class CStylesIdxTree

} // ZS::Apps::Test::QuickControls

#endif // #ifndef ZSApps_TestQuickControls_StylesIdxTree_h
