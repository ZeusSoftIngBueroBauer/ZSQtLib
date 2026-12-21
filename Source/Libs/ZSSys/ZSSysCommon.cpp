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

#include "ZSSys/ZSSysCommon.h"
#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;


/*******************************************************************************
global type definitions and constants
*******************************************************************************/

/*==============================================================================
Enum EMode
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<EMode>::s_arEnumEntries(
//------------------------------------------------------------------------------
{
    /* 0 */ SEnumEntry( static_cast<int>(EMode::Edit),      "Edit",      "E", "Edit"      ),
    /* 1 */ SEnumEntry( static_cast<int>(EMode::View),      "View",      "V", "View"      ),
    /* 2 */ SEnumEntry( static_cast<int>(EMode::Undefined), "Undefined", "?", "Undefined" )
});
/*! @endcond */


/*==============================================================================
Enum ERunMode
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<ERunMode>::s_arEnumEntries =
//------------------------------------------------------------------------------
{                        // Enumerator,                          Name,         Symbol, Text,      SCPIShort, SCPILong
    /*  0 */ SEnumEntry( static_cast<int>(ERunMode::Continuous), "Continuous", "Cont", "Continuous", "CONT", "CONTinuous" ),
    /*  1 */ SEnumEntry( static_cast<int>(ERunMode::SingleStep), "SingleStep", "Sing", "SingleStep", "SST",  "SSTep"      ),
    /*  2 */ SEnumEntry( static_cast<int>(ERunMode::Undefined),  "Undefined",  "?",    "Undefined",  "UND",  "UNDefined"  )
};
/*! @endcond */


/*==============================================================================
Enum EYesNo
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<EYesNo>::s_arEnumEntries =
//------------------------------------------------------------------------------
{                        // Enumerator,                       Name,      Symbol,  Text,   SCPIShort, SCPILong,     Alias6,      Alias7
    /*  0 */ SEnumEntry( static_cast<int>(EYesNo::No),        "No",        "No",  "No",        "NO",  "NO",       "false",      "False"     ),
    /*  1 */ SEnumEntry( static_cast<int>(EYesNo::Yes),       "Yes",       "Yes", "Yes",       "YES", "YES",       "true",      "True"      ),
    /*  2 */ SEnumEntry( static_cast<int>(EYesNo::Undefined), "Undefined", "?",   "Undefined", "UND", "UNDefined", "Undefined", "Undefined" )
};
/*! @endcond */


/*==============================================================================
Enum EStateOnOff
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<EStateOnOff>::s_arEnumEntries =
//------------------------------------------------------------------------------
{
    /*  0 */ SEnumEntry( static_cast<int>(EStateOnOff::Off),        "Off"       ),
    /*  1 */ SEnumEntry( static_cast<int>(EStateOnOff::On),         "On"        ),
    /*  2 */ SEnumEntry( static_cast<int>(EStateOnOff::Undefined),  "Undefined" )
};
/*! @endcond */


/*==============================================================================
Enum EEnabled
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<EEnabled>::s_arEnumEntries =
//------------------------------------------------------------------------------
{
    /*  0 */ SEnumEntry( static_cast<int>(EEnabled::No),        "No"  ),
    /*  1 */ SEnumEntry( static_cast<int>(EEnabled::Yes),       "Yes" ),
    /*  2 */ SEnumEntry( static_cast<int>(EEnabled::Undefined), "Undefined" )
};
/*! @endcond */

/*==============================================================================
Enum ECopyDepth
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<ECopyDepth>::s_arEnumEntries =
//------------------------------------------------------------------------------
{
    /*  0 */ SEnumEntry( static_cast<int>(ECopyDepth::FlatKeepOwnership),     "FlatKeepOwnership",     "FKO" ),
    /*  1 */ SEnumEntry( static_cast<int>(ECopyDepth::FlatReleaseOwnwership), "FlatReleaseOwnwership", "FRO" ),
    /*  2 */ SEnumEntry( static_cast<int>(ECopyDepth::Deep),                  "Deep",                  "DEE" )
};
/*! @endcond */


/*==============================================================================
Enum EObjState
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<EObjState>::s_arEnumEntries =
//------------------------------------------------------------------------------
{
    /*  0 */ SEnumEntry( static_cast<int>(EObjState::Detached),   "Detached"   ),
    /*  1 */ SEnumEntry( static_cast<int>(EObjState::Creating),   "Creating"   ),
    /*  2 */ SEnumEntry( static_cast<int>(EObjState::Created),    "Created"    ),
    /*  3 */ SEnumEntry( static_cast<int>(EObjState::Destroying), "Destroying" ),
    /*  4 */ SEnumEntry( static_cast<int>(EObjState::Destroyed),  "Destroyed"  ),
    /*  5 */ SEnumEntry( static_cast<int>(EObjState::Undefined),  "Undefined"  )
};
/*! @endcond */


/*==============================================================================
enum ERowVersion
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<ERowVersion>::s_arEnumEntries =
//------------------------------------------------------------------------------
{                       // Enumerator,                            Name,        Symbol, Text,        SCPIShort, SCPILong,    Alias6
    /* 0 */ SEnumEntry( static_cast<int>(ERowVersion::Original),  "Original",  "O",    "Original",  "ORIG",    "ORIGinal",  "Ori" ),
    /* 1 */ SEnumEntry( static_cast<int>(ERowVersion::Current),   "Current",   "C",    "Current",   "CURR",    "CURRent",   "Cur" )
};
/*! @endcond */


/*==============================================================================
enum ERowState
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<ERowState>::s_arEnumEntries =
//------------------------------------------------------------------------------
{                       // Enumerator,                          Name,       Symbol, Text,       SCPIShort, SCPILong,    Alias6
    /* 0 */ SEnumEntry( static_cast<int>(ERowState::Unchanged), "Unchanged", "",    "Unchanged", "UNCH",    "UNCHanged", "Unc" ),
    /* 1 */ SEnumEntry( static_cast<int>(ERowState::Detached),  "Detached",  "~",   "Detached",  "DET",     "DETached",  "Det" ),
    /* 2 */ SEnumEntry( static_cast<int>(ERowState::Added),     "Added",     "+",   "Added",     "ADD",     "ADDed",     "Add" ),
    /* 3 */ SEnumEntry( static_cast<int>(ERowState::Removed),   "Removed",   "-",   "Removed",   "REM",     "REMoved",   "Rem" ),
    /* 4 */ SEnumEntry( static_cast<int>(ERowState::Modified),  "Modified",  "*",   "Modified",  "MOD",     "MODified",  "Mod" ),
    /* 5 */ SEnumEntry( static_cast<int>(ERowState::Undefined), "Undefined", "?",   "Undefined", "UND",     "UNDefined", "Und" )
};
/*! @endcond */


/*==============================================================================
Enum EContentToStrFormat
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<EContentToStrFormat>::s_arEnumEntries =
//------------------------------------------------------------------------------
{
    /* 0 */ SEnumEntry( static_cast<int>(EContentToStrFormat::PlainText), "PlainText" ),
    /* 1 */ SEnumEntry( static_cast<int>(EContentToStrFormat::HtmlText),  "HtmlText"  ),
    /* 2 */ SEnumEntry( static_cast<int>(EContentToStrFormat::Undefined), "Undefined" )
};
/*! @endcond */


/*==============================================================================
Enum ESearchDirection
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<ESearchDirection>::s_arEnumEntries =
//------------------------------------------------------------------------------
{
    /* 0 */ SEnumEntry(static_cast<int>(ESearchDirection::Ascending),  "Ascending",  "A"),
    /* 1 */ SEnumEntry(static_cast<int>(ESearchDirection::Descending), "Descending", "D")
};
/*! @endcond */


/*==============================================================================
Enum EMethodDir
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<EMethodDir>::s_arEnumEntries =
//------------------------------------------------------------------------------
{
    /* 0 */ SEnumEntry( static_cast<int>(EMethodDir::Enter),     "Enter",     "E" ),
    /* 1 */ SEnumEntry( static_cast<int>(EMethodDir::Leave),     "Leave",     "L" ),
    /* 2 */ SEnumEntry( static_cast<int>(EMethodDir::None),      "None",      "N" ),
    /* 3 */ SEnumEntry( static_cast<int>(EMethodDir::Undefined), "Undefined", "?" )
};
/*! @endcond */


/*==============================================================================
Enum ETransmitDir
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<ETransmitDir>::s_arEnumEntries =
//------------------------------------------------------------------------------
{
    /* 0 */ SEnumEntry( static_cast<int>(ETransmitDir::Receive),   "Receive",   "RCV",  "In",  "I", "Read",  "R" ),
    /* 1 */ SEnumEntry( static_cast<int>(ETransmitDir::Send),      "Send",      "SND",  "Out", "O", "Write", "W" ),
    /* 2 */ SEnumEntry( static_cast<int>(ETransmitDir::Undefined), "Undefined", "?",    "",    "",  "",      ""  )
};
/*! @endcond */


/*==============================================================================
Enum EIODir
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<EIODir>::s_arEnumEntries =
//------------------------------------------------------------------------------
{                       // Enumerator,                       Name,     Symbol,    Text,        SCPIShort, SCPILong
    /* 0 */ SEnumEntry( static_cast<int>(EIODir::Out),       "In",        "I",    "In",        "IN",      "IN"        ),
    /* 1 */ SEnumEntry( static_cast<int>(EIODir::In),        "Out",       "O",    "Out",       "OUT",     "OUT"       ),
    /* 2 */ SEnumEntry( static_cast<int>(EIODir::Undefined), "Undefined", "?",    "Undefined", "UND",     "UNDefined" )
};
/*! @endcond */


/*==============================================================================
Enum EOrientation
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<EOrientation>::s_arEnumEntries =
//------------------------------------------------------------------------------
{
    /* 0 */ SEnumEntry( static_cast<int>(EOrientation::Horizontal), "Horizontal", "H", "Horizontal" ),
    /* 1 */ SEnumEntry( static_cast<int>(EOrientation::Vertical),   "Vertical",   "V", "Vertical"   )
};
/*! @endcond */


/*==============================================================================
Enum ELayoutPos
==============================================================================*/

//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<ELayoutPos>::s_arEnumEntries =
//------------------------------------------------------------------------------
{
    /* 0 */ SEnumEntry( static_cast<int>(ELayoutPos::Top), "Top" ),
    /* 1 */ SEnumEntry( static_cast<int>(ELayoutPos::Bottom), "Bottom" ),
    /* 2 */ SEnumEntry( static_cast<int>(ELayoutPos::Left), "Left" ),
    /* 3 */ SEnumEntry( static_cast<int>(ELayoutPos::Right), "Right" ),
    /* 4 */ SEnumEntry( static_cast<int>(ELayoutPos::Center), "Center" )
};


/*==============================================================================
Enum EScaleAxis
==============================================================================*/

//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<EScaleAxis>::s_arEnumEntries =
//------------------------------------------------------------------------------
{
    /* 0 */ SEnumEntry( static_cast<int>(EScaleAxis::X), "X" ),
    /* 1 */ SEnumEntry( static_cast<int>(EScaleAxis::Y), "Y" )
};


/*==============================================================================
Enum EYScaleAxisOrientation
==============================================================================*/

//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<EYScaleAxisOrientation>::s_arEnumEntries =
//------------------------------------------------------------------------------
{
    /* 0 */ SEnumEntry( static_cast<int>(EYScaleAxisOrientation::TopDown), "TopDown", "TD", "Top Down" ),
    /* 1 */ SEnumEntry( static_cast<int>(EYScaleAxisOrientation::BottomUp), "BottomUp", "BU", "Bottom Up" )
};


/*==============================================================================
Enum ESpacing
==============================================================================*/

//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<ESpacing>::s_arEnumEntries =
//------------------------------------------------------------------------------
{
    /* 0 */ SEnumEntry( static_cast<int>(ESpacing::Linear), "Linear" ),
    /* 1 */ SEnumEntry( static_cast<int>(ESpacing::Logarithmic), "Logarithmic" )
};


/*==============================================================================
Enum EDivLineLayer
==============================================================================*/

//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<EDivLineLayer>::s_arEnumEntries =
//------------------------------------------------------------------------------
{
    /* 0 */ SEnumEntry( static_cast<int>(EDivLineLayer::Main), "Main" ),
    /* 1 */ SEnumEntry( static_cast<int>(EDivLineLayer::Sub), "Sub" )
};


/*==============================================================================
Enum EComparisonOperator
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<EComparisonOperator>::s_arEnumEntries =
//------------------------------------------------------------------------------
{
    /* 0 */ SEnumEntry( static_cast<int>(EComparisonOperator::Equal),     "Equal",     "==" ),
    /* 1 */ SEnumEntry( static_cast<int>(EComparisonOperator::Unequal),   "Unequal",   "!=" ),
    /* 2 */ SEnumEntry( static_cast<int>(EComparisonOperator::Undefined), "Undefined", "?"  )
};
/*! @endcond */


/*==============================================================================
Enum EValueValidity
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<EValueValidity>::s_arEnumEntries =
//------------------------------------------------------------------------------
{                       // Enumerator,                               Name,        Symbol,   Text,        SCPIShort, SCPILong,    Alias6,    Alias7
    /* 0 */ SEnumEntry( static_cast<int>(EValueValidity::Invalid),   "Invalid",   "---",    "Invalid",   "INV",     "INValid",   "Inv",      "-" ),
    /* 1 */ SEnumEntry( static_cast<int>(EValueValidity::Null),      "Null",      "(null)", "Null",      "nullptr", "nullptr",   "N",        "n" ),
    /* 2 */ SEnumEntry( static_cast<int>(EValueValidity::Valid),     "Valid",     "",       "Valid",     "VAL",     "VALid",     "Val",       "" ),
    /* 3 */ SEnumEntry( static_cast<int>(EValueValidity::Undefined), "Undefined", "?",      "Undefined", "UND",     "UNDefined", "Undefined", "" )
};
/*! @endcond */


/*==============================================================================
enum EDimensionType
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<EDimensionType>::s_arEnumEntries =
//------------------------------------------------------------------------------
{                       // Enumerator,                                     Name,           Symbol, Text,            SCPIShort, SCPILong
    /* 0 */ SEnumEntry( static_cast<int>(EDimensionType::SingleValue),     "SingleValue",     "S", "Single Value",     "SING", "SINGle"       ),
    /* 1 */ SEnumEntry( static_cast<int>(EDimensionType::OneDimensional),  "OneDimensional",  "O", "One Dimensional",  "ONED", "ODIMensional" ),
    /* 2 */ SEnumEntry( static_cast<int>(EDimensionType::MoreDimensional), "MoreDimensional", "M", "More Dimensional", "MDIM", "MDIMensional" ),
    /* 3 */ SEnumEntry( static_cast<int>(EDimensionType::Undefined),       "Undefined",       "?", "Undefined",        "UND",  "UNDefined"    )
};
/*! @endcond */


/*==============================================================================
enum EArrayIndex
==============================================================================*/

//------------------------------------------------------------------------------
/*! Negative values for array indices are invalid. Some of those negative values
    are used to indicate special ranges or special elements within the array.
    This method checks whether the provide index is one of those special range
    indices and returns the special range in human readable string represantion.
    If the index is greater or equal than zero this index value is converted.

    @ingroup _GRP_Namespace_ZS_System_Enumerations_Enumerations

    @param i_idx [in] Index to be converted.
    @param i_alias [in] Desired type of string. If set to Symbol a short version
                        will be returned. Otherwise a longer string.

    @return String representation of the given enumerator.
*/
QString ZS::System::arrayIndex2Str( int i_idx, EEnumEntryAliasStr i_alias )
//------------------------------------------------------------------------------
{
    QString str;

    if( i_idx >= 0 )
    {
        str = QString::number(i_idx);
    }
    else if( i_idx == EArrayIndexUndefined )
    {
        if( i_alias == EEnumEntryAliasStrSymbol )
        {
            str = "U";
        }
        else
        {
            str = "Undefined";
        }
    }
    else if( i_idx == EArrayIndexFirstElement )
    {
        if( i_alias == EEnumEntryAliasStrSymbol )
        {
            str = "F";
        }
        else
        {
            str = "First";
        }
    }
    else if( i_idx == EArrayIndexLastElement )
    {
        if( i_alias == EEnumEntryAliasStrSymbol )
        {
            str = "L";
        }
        else
        {
            str = "Last";
        }
    }
    else if( i_idx == EArrayIndexCountAllElements )
    {
        if( i_alias == EEnumEntryAliasStrSymbol )
        {
            str = "A";
        }
        else
        {
            str = "All";
        }
    }
    else
    {
        str = "OutOfRange (" + QString::number(i_idx) + ")";
    }

    return str;

} // arrayIndex2Str

//------------------------------------------------------------------------------
/*! Checks whether the given index is in the allowed range.

    @ingroup _GRP_Namespace_ZS_System_AuxiliaryMethods

    @param i_idx [in] Index to be checked.
    @param i_iArrLen [in] Array length for the index. The index must be in range [0..(ArrLen-1)].
    @param i_bAllowSpecialArrayIndices [in] Defines whether the special array index definitions
                      (some negative index values) are allowed.

    @return true if the index is in the allowed range - false otherwise.
*/
bool ZS::System::isValidIndex( int i_idx, int i_iArrLen, bool i_bAllowSpecialArrayIndices )
//------------------------------------------------------------------------------
{
    bool bIsValid = false;

    if( i_iArrLen > 0 )
    {
        if( i_idx >= 0 && i_idx < i_iArrLen )
        {
            bIsValid = true;
        }
        else if( i_bAllowSpecialArrayIndices )
        {
            if( i_idx == EArrayIndexFirstElement || i_idx == EArrayIndexLastElement )
            {
                bIsValid = true;
            }
        }
    }

    return bIsValid;

} // isValidIndex

//------------------------------------------------------------------------------
/*! Checks whether a section within an array defined by start index and number
    of indices is in the allowed range.

    @ingroup _GRP_Namespace_ZS_System_AuxiliaryMethods

    @param i_idxStart [in] Start index of the section to be checked.
    @param i_iIdxCount [in] Number of indices of the section to be checked.
    @param i_iArrLen [in] Array length for the index. The index must be in range [0..(ArrLen-1)].
    @param i_bAllowSpecialArrayIndices [in] Defines whether the special array index definitions
                      (some negative index values) are allowed.

    @return true if the section is in the allowed range - false otherwise.
*/
bool ZS::System::isValidRange( int i_idxStart, int i_iIdxCount, int i_iArrLen, bool i_bAllowSpecialArrayIndices )
//------------------------------------------------------------------------------
{
    bool bIsValid = false;

    if( i_iArrLen > 0 )
    {
        int idxStart  = i_idxStart;
        int iIdxCount = i_iIdxCount;

        bIsValid = true;

        if( i_idxStart < 0 )
        {
            bIsValid = false;

            if( i_bAllowSpecialArrayIndices )
            {
                if( i_idxStart == EArrayIndexFirstElement )
                {
                    idxStart = 0;
                    bIsValid = true;
                }
                else if( i_idxStart == EArrayIndexLastElement )
                {
                    idxStart = i_iArrLen-1;
                    bIsValid = true;
                }
            }
        }

        if( bIsValid && i_iIdxCount < 0 )
        {
            bIsValid = false;

            if( i_iIdxCount == EArrayIndexCountAllElements )
            {
                iIdxCount = i_iArrLen - idxStart;
                bIsValid = true;
            }
        }

        if( bIsValid )
        {
            bIsValid = false;

            if( i_bAllowSpecialArrayIndices )
            {
                if( idxStart + iIdxCount <= i_iArrLen )
                {
                    bIsValid = true;
                }
            }
        }
    }

    return bIsValid;

} // isValidRange

//------------------------------------------------------------------------------
/*! Aligns the given index count to the given range.

    @ingroup _GRP_Namespace_ZS_System_AuxiliaryMethods

    @param i_idxCount [in] Index count of the section to be aligned.
                     EArrayIndexCountAllElements may also be used to adjust
                     the index to the maximum count.
    @param i_iArrLen [in] Array length for the index. The resulting index will be in range [0..(ArrLen-1)].
    @param i_bLimitToArrLen [in] Defines whether the returned index value should
                      be adjusted to the maximum allowed value.

    @return Aligned index.
*/
int ZS::System::toArrayLen( int i_idxCount, int i_iArrLen, bool i_bLimitToArrLen )
//------------------------------------------------------------------------------
{
    int idxCount = 0;

    if( i_idxCount == EArrayIndexCountAllElements )
    {
        idxCount = i_iArrLen;
    }
    else if( i_idxCount >= 0 )
    {
        idxCount = i_idxCount;

        if( i_bLimitToArrLen && i_idxCount > i_iArrLen )
        {
            idxCount = i_iArrLen;
        }
    }
    return idxCount;

} // toArrayLen

//------------------------------------------------------------------------------
/*! Aligns the given index count to the given range.

    @ingroup _GRP_Namespace_ZS_System_AuxiliaryMethods

    @param i_idx [in] Index to be aligned.
                     EArrayIndexFirstElement may also be used to adjust the index to the minimum possible value.
                     EArrayIndexLastElement may also be used to adjust the index to the maximum possible value.
    @param i_iArrLen [in] Array length for the index. The resulting index will be in range [0..(ArrLen-1)].
    @param i_bLimitToArrLen [in] Defines whether the returned index value should
                      be adjusted to be within the minimum and maximum allowed value.

    @return Aligned index.
*/
int ZS::System::toArrayIndex( int i_idx, int i_iArrLen, bool i_bLimitToArrLen )
//------------------------------------------------------------------------------
{
    int idx = i_idx;

    if( i_idx == EArrayIndexFirstElement )
    {
        if( i_iArrLen > 0 )
        {
            idx = 0;
        }
        else
        {
            idx = -1;
        }
    }
    else if( i_idx == EArrayIndexLastElement )
    {
        if( i_iArrLen > 0 )
        {
            idx = i_iArrLen-1;
        }
        else
        {
            idx = -1;
        }
    }
    else if( i_idx >= 0 )
    {
        idx = i_idx;

        if( i_bLimitToArrLen && idx >= i_iArrLen )
        {
            idx = i_iArrLen > 0 ? i_iArrLen-1 : 0;
        }
    }
    return idx;

} // toArrayIndex

//------------------------------------------------------------------------------
/*! Returns the minimum and maximul index values of the given section.

    @ingroup _GRP_Namespace_ZS_System_AuxiliaryMethods

    @param i_iArrIdx [in] Index to be aligned.
                     EArrayIndexFirstElement may also be used to adjust the range
                     to just comprise the first element in the array.
                     EArrayIndexLastElement may also be used to adjust the range
                     to just comprise the last element in the array.
                     EArrayIndexCountAllElements may also be used to adjust the range
                     to comprise the whole valid range.
    @param i_iArrLen [in] Array length for the index. The resulting index will be in range [0..(ArrLen-1)].
    @param o_pIdxMin [out] Minimum index value of the range.
    @param o_pIdxMax [out] Maximum index value of the range.
*/
void ZS::System::getMinMaxArrayRange(
    int  i_iArrIdx,
    int  i_iArrLen,
    int* o_pIdxMin,
    int* o_pIdxMax )
//------------------------------------------------------------------------------
{
    int idxMin = 0;
    int idxMax = -1;

    if( i_iArrLen > 0 )
    {
        if( i_iArrIdx >= 0 && i_iArrIdx < i_iArrLen )
        {
            idxMin = i_iArrIdx;
            idxMax = i_iArrIdx;
        }
        else if( i_iArrIdx == EArrayIndexFirstElement )
        {
            idxMin = 0;
            idxMax = 0;
        }
        else if( i_iArrIdx == EArrayIndexLastElement )
        {
            idxMin = i_iArrLen-1;
            idxMax = i_iArrLen-1;
        }
        else if( i_iArrIdx == EArrayIndexCountAllElements )
        {
            idxMin = 0;
            idxMax = i_iArrLen-1;
        }
    }

    if( o_pIdxMin != nullptr )
    {
        *o_pIdxMin = idxMin;
    }
    if( o_pIdxMax != nullptr )
    {
        *o_pIdxMax = idxMax;
    }

} // getMinMaxArrayRange

//------------------------------------------------------------------------------
/*! Returns the minimum and maximul index values of the given section.

    @ingroup _GRP_Namespace_ZS_System_AuxiliaryMethods

    @param i_idxStart [in] Start index of the section to be aligned.
                     EArrayIndexFirstElement may also be used to adjust the range
                     to start from the first element in the array.
                     EArrayIndexLastElement may also be used to adjust the range
                     to start from the last element in the array.
    @param i_iIdxCount [in] Number of indices in the section to be aligned.
                     EArrayIndexCountAllElements may also be used to adjust the range
                     to comprise the whole valid range.
    @param i_iArrLen [in] Array length for the index. The resulting index will be in range [0..(ArrLen-1)].
    @param o_pIdxMin [out] Minimum index value of the range.
    @param o_pIdxMax [out] Maximum index value of the range.
*/
void ZS::System::getMinMaxArrayRange(
    int  i_idxStart,
    int  i_iIdxCount,
    int  i_iArrLen,
    int* o_pIdxMin,
    int* o_pIdxMax )
//------------------------------------------------------------------------------
{
    int idxMin = 0;
    int idxMax = -1;

    if( i_iArrLen > 0 )
    {
        int idxStart  = i_idxStart;
        int iIdxCount = i_iIdxCount;

        if( i_idxStart < 0 )
        {
            if( i_idxStart == EArrayIndexFirstElement )
            {
                idxStart = 0;
            }
            else if( i_idxStart == EArrayIndexLastElement )
            {
                idxStart = i_iArrLen-1;
            }
        }

        if( i_iIdxCount == EArrayIndexCountAllElements )
        {
            iIdxCount = i_iArrLen - idxStart;
        }

        if( idxStart >= 0 && (idxStart + iIdxCount <= i_iArrLen) )
        {
            idxMin = idxStart;
            idxMax = idxStart + iIdxCount - 1;
        }
    }

    if( o_pIdxMin != nullptr )
    {
        *o_pIdxMin = idxMin;
    }
    if( o_pIdxMax != nullptr )
    {
        *o_pIdxMax = idxMax;
    }

} // getMinMaxArrayRange

//------------------------------------------------------------------------------
/*! Returns the minimum index value and the number of indices of the given section.

    @ingroup _GRP_Namespace_ZS_System_AuxiliaryMethods

    @param i_idxStart [in] Start index of the section to be aligned.
                     EArrayIndexFirstElement may also be used to adjust the range
                     to start from the first element in the array.
                     EArrayIndexLastElement may also be used to adjust the range
                     to start from the last element in the array.
    @param i_iArrLen [in] Array length for the index. The resulting index will be in range [0..(ArrLen-1)].
    @param o_pIdxMin [out] Minimum index value of the range.
    @param o_piIdxCount [out] Number of indices in the range.
*/
void ZS::System::getMinCountArrayRange(
    int  i_idxStart,
    int  i_iArrLen,
    int* o_pIdxMin,
    int* o_piIdxCount )
//------------------------------------------------------------------------------
{
    int idxMin;
    int idxMax;

    getMinMaxArrayRange( i_idxStart, i_iArrLen, &idxMin, &idxMax );

    if( o_pIdxMin != nullptr )
    {
        *o_pIdxMin = idxMin;
    }
    if( o_piIdxCount != nullptr )
    {
        *o_piIdxCount = idxMax - idxMin + 1;
    }

} // getMinCountArrayRange

//------------------------------------------------------------------------------
/*! Returns the minimum index value and the number of indices of the given section.

    @ingroup _GRP_Namespace_ZS_System_AuxiliaryMethods

    @param i_idxStart [in] Start index of the section to be aligned.
                     EArrayIndexFirstElement may also be used to adjust the range
                     to start from the first element in the array.
                     EArrayIndexLastElement may also be used to adjust the range
                     to start from the last element in the array.
    @param i_iIdxCount [in] Number of indices in the section to be aligned.
                     EArrayIndexCountAllElements may also be used to adjust the range
                     to comprise the whole valid range.
    @param i_iArrLen [in] Array length for the index. The resulting index will be in range [0..(ArrLen-1)].
    @param o_pIdxMin [out] Minimum index value of the range.
    @param o_piIdxCount [out] Number of indices in the range.
*/
void ZS::System::getMinCountArrayRange(
    int  i_idxStart,
    int  i_iIdxCount,
    int  i_iArrLen,
    int* o_pIdxMin,
    int* o_piIdxCount )
//------------------------------------------------------------------------------
{
    int idxMin;
    int idxMax;

    getMinMaxArrayRange( i_idxStart, i_iIdxCount, i_iArrLen, &idxMin, &idxMax );

    if( o_pIdxMin != nullptr )
    {
        *o_pIdxMin = idxMin;
    }
    if( o_piIdxCount != nullptr )
    {
        *o_piIdxCount = idxMax - idxMin + 1;
    }

} // getMinCountArrayRange


/*==============================================================================
Enum EMethodTraceDetailLevel
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<EMethodTraceDetailLevel>::s_arEnumEntries{
//------------------------------------------------------------------------------
    /* 0 */ SEnumEntry( static_cast<int>(EMethodTraceDetailLevel::None),         "None",         "-",    "None",               "NONE", "NONE"      ),
    /* 1 */ SEnumEntry( static_cast<int>(EMethodTraceDetailLevel::EnterLeave),   "EnterLeave",   "EL",   "Enter Leave",        "ELEA", "ELEAve"    ),
    /* 2 */ SEnumEntry( static_cast<int>(EMethodTraceDetailLevel::ArgsNormal),   "ArgsNormal",   "Args", "Arguments Normal",   "ANOR", "ANORmal"   ),
    /* 3 */ SEnumEntry( static_cast<int>(EMethodTraceDetailLevel::ArgsDetailed), "ArgsDetailed", "Int",  "Arguments Detailed", "ADET", "ADETailed" ),
    /* 4 */ SEnumEntry( static_cast<int>(EMethodTraceDetailLevel::ArgsVerbose),  "ArgsVerbose",  "Inf",  "Arguments Verbose",  "AVER", "AVERbose"  ),
    /* 5 */ SEnumEntry( static_cast<int>(EMethodTraceDetailLevel::Undefined),    "Undefined",    "?",    "Undefined",          "UND",  "UNDefined" )
};
/*! @endcond */

/*==============================================================================
Enum ELogDetailLevel
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<ELogDetailLevel>::s_arEnumEntries =
//------------------------------------------------------------------------------
{
    /* 0 */ SEnumEntry( static_cast<int>(ELogDetailLevel::None),           "None",           "-",   "None",            "NONE", "NONE"      ),
    /* 1 */ SEnumEntry( static_cast<int>(ELogDetailLevel::Fatal),          "Fatal",          "F",   "Fatal",           "FAT",  "FATal"     ),
    /* 2 */ SEnumEntry( static_cast<int>(ELogDetailLevel::Error),          "Error",          "E",   "Error",           "ERR",  "ERRor"     ),
    /* 3 */ SEnumEntry( static_cast<int>(ELogDetailLevel::Warning),        "Warning",        "W",   "Warning",         "WARN", "WARNing"   ),
    /* 4 */ SEnumEntry( static_cast<int>(ELogDetailLevel::Notice),         "Notice",         "N",   "Notice",          "NOT",  "NOTice"    ),
    /* 5 */ SEnumEntry( static_cast<int>(ELogDetailLevel::Info),           "Info",           "I",   "Info",            "INFO", "INFO"      ),
    /* 6 */ SEnumEntry( static_cast<int>(ELogDetailLevel::Debug),          "Debug",          "D",   "Debug",           "DEB",  "DEBug"     ),
    /* 7 */ SEnumEntry( static_cast<int>(ELogDetailLevel::DebugDetailed),  "DebugDetailed",  "DD",  "Debug Detailed",  "DDET", "DDETailed" ),
    /* 8 */ SEnumEntry( static_cast<int>(ELogDetailLevel::DebugVerbose),   "DebugVerbose",   "DV",  "Debug Verbose",   "DVER", "DVERbose"  ),
    /* 9 */ SEnumEntry( static_cast<int>(ELogDetailLevel::Undefined),      "Undefined",      "?",   "Undefined",       "UND",  "UNDefined" )
};
/*! @endcond */

/*==============================================================================
Enum EMethodTraceFilterProperty
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<EMethodTraceFilterProperty>::s_arEnumEntries =
//------------------------------------------------------------------------------
{
    /* 0 */ SEnumEntry(static_cast<int>(EMethodTraceFilterProperty::Undefined),  "Undefined",  "-"),
    /* 1 */ SEnumEntry(static_cast<int>(EMethodTraceFilterProperty::ObjectName), "ObjectName", "O"),
    /* 2 */ SEnumEntry(static_cast<int>(EMethodTraceFilterProperty::MethodName), "MethodName", "M"),
    /* 3 */ SEnumEntry(static_cast<int>(EMethodTraceFilterProperty::TraceData),  "TraceData",  "D")
};
/*! @endcond */

/*==============================================================================
Enum EMethodTraceFilterExpression
==============================================================================*/

/*! @cond */
//------------------------------------------------------------------------------
template<> const QVector<SEnumEntry> CEnum<EMethodTraceFilterExpressionType>::s_arEnumEntries =
//------------------------------------------------------------------------------
{
    /* 0 */ SEnumEntry(static_cast<int>(EMethodTraceFilterExpressionType::Undefined), "Undefined", "-"),
    /* 1 */ SEnumEntry(static_cast<int>(EMethodTraceFilterExpressionType::Include),   "Include",   "I"),
    /* 2 */ SEnumEntry(static_cast<int>(EMethodTraceFilterExpressionType::Exclude),   "Exclude",   "E")
};
/*! @endcond */
