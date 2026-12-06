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

#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactories.h"
#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactory.h"

#include "ZSSys/ZSSysErrResult.h"
#include "ZSSys/ZSSysException.h"
#include "ZSSys/ZSSysIdxTree.h"
#include "ZSSys/ZSSysTrcAdminObj.h"
#include "ZSSys/ZSSysTrcMethod.h"
#include "ZSSys/ZSSysTrcServer.h"

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::Draw;


/*******************************************************************************
class ZSDRAWDLL_API CObjFactory
*******************************************************************************/

/*==============================================================================
public: // class members
==============================================================================*/

const QString CObjFactories::c_strGroupSeparater = "::";
const QString CObjFactories::c_strGroupNameStandardShapes = "Standard Shapes";
const QString CObjFactories::c_strGroupNameConnections = "Connections";

static CObjFactories* s_pTheInst = nullptr;

/*==============================================================================
public: // class methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Creates an instance of the singleton class and returns the pointer to
           the created instance.

    @note To avoid that a memory leak is reported when quitting the application
          the application should create the singleton instance during startup and
          should destroy the instance during shutdown.

    @note Throws an exception if the singleton is already instantiated.
*/
CObjFactories* CObjFactories::createInstance()
//------------------------------------------------------------------------------
{
    if (s_pTheInst != nullptr) {
        throw CException(__FILE__, __LINE__, EResultSingletonClassAlreadyInstantiated);
    }
    s_pTheInst = new CObjFactories();
    return s_pTheInst;
}

//------------------------------------------------------------------------------
/*! @brief Destroys the singleton class.

    @note This method should be called to avoid that a memory leak is reported
          when quitting the application.

    @note Throws an exception if the singleton singleton has not been created or
          the passed pointer to the singleton class is not equal to the stored pointer.
*/
void CObjFactories::destroyInstance(CObjFactories* i_pObjFactories)
//------------------------------------------------------------------------------
{
    if (s_pTheInst == nullptr) {
        throw CException(__FILE__, __LINE__, EResultSingletonClassNotInstantiated);
    }
    if (s_pTheInst != i_pObjFactories) {
        throw CException(__FILE__, __LINE__, EResultInvalidMethodCall);
    }
    try {
        delete s_pTheInst;
    }
    catch (...) {
    }
    s_pTheInst = nullptr;
}

//------------------------------------------------------------------------------
/*! @brief Checks whether factories for the given group name are registered.

    @param [in] i_strGroupName
        Group name to be checked.
        (e.g. "Standard Shapes", "Connections", "QtWidgets", "Electricity").
*/
bool CObjFactories::isFactoryGroupRegistered(const QString& i_strGroupName)
//------------------------------------------------------------------------------
{
    bool bIsRegistered = false;
    CObjFactories* pObjFactories = getInstance();
    if (pObjFactories != nullptr) {
        bIsRegistered = (pObjFactories->m_pIdxTree->findBranch(i_strGroupName) != nullptr);
    }
    return bIsRegistered;
}

//------------------------------------------------------------------------------
/*! @brief Returns a reference to the factory for the given factory path name or
           nullptr, if a factory with the path name is not registered.

    @param [in] i_strFactoryPath
        Path name of the factory.
        (e.g. "Standard Shapes::Line", "Connections::ConnectionLine",
        "QtWidgets::CheckBox", "Electricity::Resistor").
        Use "c_strGroupSeparator" ("::") to separate group name from type name.
*/
CObjFactory* CObjFactories::getObjFactory(const QString& i_strFactoryPath)
//------------------------------------------------------------------------------
{
    CObjFactory* pObjFactory = nullptr;
    CObjFactories* pObjFactories = getInstance();
    if (pObjFactories != nullptr) {
        pObjFactory = dynamic_cast<CObjFactory*>(
            pObjFactories->m_pIdxTree->findLeave(i_strFactoryPath));
    }
    return pObjFactory;
}

//------------------------------------------------------------------------------
/*! @brief Returns a reference to the factory for the given factory group name and
           object type or nullptr, if a factory with the path name is not registered.

    @param [in] i_strGroupName
        Group name to be checked.
        (e.g. "Standard Shapes", "Connections", "QtWidgets", "Electricity").
    @param [in] i_eGraphObjType
        Type of the graphic items created by the factory.
*/
CObjFactory* CObjFactories::getObjFactory(
    const QString& i_strFactoryGroupName, EGraphObjType i_eGraphObjType)
//------------------------------------------------------------------------------
{
    CObjFactory* pObjFactory = nullptr;
    CObjFactories* pObjFactories = getInstance();
    if (pObjFactories != nullptr) {
        QString strFactoryPath = pObjFactories->m_pIdxTree->buildPathStr(
            i_strFactoryGroupName, graphObjType2Str(i_eGraphObjType));
        pObjFactory = dynamic_cast<CObjFactory*>(
            pObjFactories->m_pIdxTree->findLeave(strFactoryPath));
    }
    return pObjFactory;
}

//------------------------------------------------------------------------------
/*! @brief Returns a reference to the factory for the given factory group name and
           object type name or nullptr, if a factory with the path name is not registered.

    @param [in] i_strGroupName
        Group name to be checked.
        (e.g. "Standard Shapes", "Connections", "QtWidgets", "Electricity").
    @param [in] i_strGraphObjType
        Type as string of the graphic items created by the factory
        (e.g. "Line", "Rect", "CheckBox", "Resistor").
        The type as string becomes the name of the index tree leave entry.
*/
CObjFactory* CObjFactories::getObjFactory(
    const QString& i_strFactoryGroupName, const QString& i_strGraphObjType)
//------------------------------------------------------------------------------
{
    CObjFactory* pObjFactory = nullptr;
    CObjFactories* pObjFactories = getInstance();
    if (pObjFactories != nullptr) {
        QString strFactoryPath = pObjFactories->m_pIdxTree->buildPathStr(
            i_strFactoryGroupName, i_strGraphObjType);
        pObjFactory = dynamic_cast<CObjFactory*>(
            pObjFactories->m_pIdxTree->findLeave(strFactoryPath));
    }
    return pObjFactory;
}

//------------------------------------------------------------------------------
/*! @brief Adds the passed factory to the container.

    @note Throws an exception if a factory with the group name and graph object type
          of the passed factory is already registered or if the singleton instance
          of the factories container is not existing.
*/
void CObjFactories::addObjFactory(CObjFactory* i_pObjFactory)
//------------------------------------------------------------------------------
{
    CObjFactories* pObjFactories = getInstance();
    if (pObjFactories == nullptr) {
        throw CException(__FILE__, __LINE__, EResultSingletonClassNotInstantiated);
    }
    QString strGroupName = i_pObjFactory->groupName();
    QString strGraphObjType = i_pObjFactory->graphObjTypeAsString();
    if (getObjFactory(strGroupName, strGraphObjType) != nullptr) {
        throw ZS::System::CException(__FILE__, __LINE__, EResultObjAlreadyRegistered);
    }
    pObjFactories->m_pIdxTree->add(i_pObjFactory, strGroupName);
}

//------------------------------------------------------------------------------
/*! @brief Removes the passed factory from the container.

    @note Throws an exception if a factory with the group name and graph object type
          of the passed factory has not been registered or if the singleton instance
          of the factories container is not existing.
*/
void CObjFactories::removeObjFactory(CObjFactory* i_pObjFactory)
//------------------------------------------------------------------------------
{
    CObjFactories* pObjFactories = getInstance();
    if (pObjFactories == nullptr) {
        throw CException(__FILE__, __LINE__, EResultSingletonClassNotInstantiated);
    }
    QString strGroupName = i_pObjFactory->groupName();
    QString strGraphObjType = i_pObjFactory->graphObjTypeAsString();
    if (getObjFactory(strGroupName, strGraphObjType) == nullptr) {
        throw ZS::System::CException(__FILE__, __LINE__, EResultObjNotRegistered);
    }
    pObjFactories->m_pIdxTree->remove(i_pObjFactory);
}

//------------------------------------------------------------------------------
/*! @brief Releases (destroys) all registered object factories.

    @note This method should be called when quitting the application.
*/
void CObjFactories::releaseAllObjFactories()
//------------------------------------------------------------------------------
{
    CObjFactories* pObjFactories = getInstance();
    if (pObjFactories == nullptr) {
        throw CException(__FILE__, __LINE__, EResultSingletonClassNotInstantiated);
    }
    pObjFactories->m_pIdxTree->clear();
}

//------------------------------------------------------------------------------
/*! @brief Returns a reference to the index tree of all registered factories.
*/
ZS::System::CIdxTree* CObjFactories::idxTree()
//------------------------------------------------------------------------------
{
    CObjFactories* pObjFactories = getInstance();
    if (pObjFactories == nullptr) {
        throw CException(__FILE__, __LINE__, EResultSingletonClassNotInstantiated);
    }
    return pObjFactories->m_pIdxTree;
}

/*==============================================================================
protected: // class methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Returns a reference to the singleton class or nullptr, if the singleton
           has not been created.
*/
CObjFactories* CObjFactories::getInstance()
//------------------------------------------------------------------------------
{
    if (s_pTheInst == nullptr) {
        return createInstance();
    }
    return s_pTheInst;
}

/*==============================================================================
protected: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Creates an instance of the object factory container.
*/
CObjFactories::CObjFactories() :
//------------------------------------------------------------------------------
    QObject(),
    m_pIdxTree(new CIdxTree("DrawObjectFactories", nullptr, c_strGroupSeparater))
{
}

//------------------------------------------------------------------------------
/*! @brief Destructor.
*/
CObjFactories::~CObjFactories()
//------------------------------------------------------------------------------
{
    try {
        delete m_pIdxTree;
    }
    catch (...) {
    }
    m_pIdxTree = nullptr;
}
