cmake_minimum_required(VERSION 3.5 FATAL_ERROR)

project(ZSDraw)

message(STATUS "")
message(STATUS "---------------------------------------------------------------------------------------------")
message(STATUS "-> ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "")

message(STATUS "CMAKE_PROJECT_NAME:       ${CMAKE_PROJECT_NAME}")
message(STATUS "PROJECT_NAME:             ${PROJECT_NAME}")

message(STATUS "CMAKE_SOURCE_DIR:         ${CMAKE_SOURCE_DIR}")
message(STATUS "CMAKE_CURRENT_SOURCE_DIR: ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "PROJECT_SOURCE_DIR:       ${PROJECT_SOURCE_DIR}")

message(STATUS "CMAKE_BINARY_DIR:         ${CMAKE_BINARY_DIR}")
message(STATUS "CMAKE_CURRENT_BINARY_DIR: ${CMAKE_CURRENT_BINARY_DIR}")
message(STATUS "PROJECT_BINARY_DIR:       ${PROJECT_BINARY_DIR}")

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# In source code the headers are included together with the ${PROJECT_NAME} as follows:
# include "${PROJECT_NAME}/HeaderFileName.h"
# e.g. #include "ZSSys/ZSSysIdxTree.h"
# For "target_include_directories" the header path without ${PROJECT_NAME} must be
# passed and therefore _HeadersPath will be defined without ${PROJECT_NAME} so that
# this define can be used further one in this CMake list file.
# _SourcePaths will be defined in the same way.
set(_HeadersPath ${CMAKE_CURRENT_SOURCE_DIR}/../../../Include/Libs)
set(_SourcesPath ${CMAKE_CURRENT_SOURCE_DIR}/../../../Source/Libs)
set(_ResourcesPath ${CMAKE_CURRENT_SOURCE_DIR}/../../../Resources/Libs)

list(APPEND _HeadersCommon
    ${_HeadersPath}/${PROJECT_NAME}/Common/ZSDrawAux.h
    ${_HeadersPath}/${PROJECT_NAME}/Common/ZSDrawCommon.h
    ${_HeadersPath}/${PROJECT_NAME}/Common/ZSDrawDllMain.h
    ${_HeadersPath}/${PROJECT_NAME}/Common/ZSDrawGridSettings.h
    ${_HeadersPath}/${PROJECT_NAME}/Common/ZSDrawingSize.h
    ${_HeadersPath}/${PROJECT_NAME}/Common/ZSDrawMsg.h
    ${_HeadersPath}/${PROJECT_NAME}/Common/ZSDrawPhysValLine.h
    ${_HeadersPath}/${PROJECT_NAME}/Common/ZSDrawPhysValPoint.h
    ${_HeadersPath}/${PROJECT_NAME}/Common/ZSDrawPhysValPolygon.h
    ${_HeadersPath}/${PROJECT_NAME}/Common/ZSDrawPhysValRect.h
    ${_HeadersPath}/${PROJECT_NAME}/Common/ZSDrawPhysValShape.h
    ${_HeadersPath}/${PROJECT_NAME}/Common/ZSDrawPhysValSize.h
    ${_HeadersPath}/${PROJECT_NAME}/Common/ZSDrawSettings.h
    ${_HeadersPath}/${PROJECT_NAME}/Common/ZSDrawUnits.h
)

list(APPEND _HeadersDrawing
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/ZSDrawingScene.h
)

list(APPEND _HeadersDrawingGraphObjs
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphicsTextItem.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObj.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjConnectionLine.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjConnectionPoint.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjEllipse.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjGroup.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjLabel.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjLabelGeometryAngle.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjLabelGeometryDX.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjLabelGeometryDY.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjLabelGeometryHeight.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjLabelGeometryLength.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjLabelGeometryPosition.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjLabelGeometryWidth.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjLine.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjPixmap.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjPolygon.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjRect.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjSelectionPoint.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjText.h
)

list(APPEND _HeadersDrawingObjFactories
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactories.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactory.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactoryConnectionLine.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactoryConnectionPoint.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactoryEllipse.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactoryGroup.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactoryLine.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactoryPixmap.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactoryPolygon.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactoryPolyline.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactoryRect.h
    ${_HeadersPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactoryText.h
)

list(APPEND _HeadersWidgetsDrawing
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/Drawing/ZSDrawGridLabels.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/Drawing/ZSDrawingView.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/Drawing/ZSDrawingViewDrawSettingsDlg.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/Drawing/ZSDrawingViewDrawSettingsWdgt.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/Drawing/ZSDrawingViewPropertiesDlg.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/Drawing/ZSDrawingViewPropertiesWdgt.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/Drawing/ZSDrawingWidget.h
)

list(APPEND _HeadersWidgetsGraphObjFormat
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjFormat/ZSDrawDlgFormatGraphObjs.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjFormat/ZSDrawWdgtFormatGraphObjs.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjFormat/ZSDrawWdgtFormatGraphObjsFillStyle.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjFormat/ZSDrawWdgtFormatGraphObjsGeometry.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjFormat/ZSDrawWdgtFormatGraphObjsLineStyle.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjFormat/ZSDrawWdgtFormatGraphObjsLabels.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjFormat/ZSDrawWdgtFormatGraphObjsLabelVisibilities.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjFormat/ZSDrawWdgtFormatGraphObjsText.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjFormat/ZSDrawWdgtFormatGraphObjsTextStyle.h
)

list(APPEND _HeadersWidgetsGraphObjsCommon
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjFillStylePropertiesWdgt.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjGridStylePropertiesWdgt.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjLabelsModel.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjLabelsPropertiesWdgt.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjLineStylePropertiesWdgt.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjPaintOptionsModel.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjPaintOptionsPropertiesWdgt.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjPropertiesAbstractWdgt.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjsPropertiesWdgtStack.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjStackingOrderPropertiesWdgt.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjTextStylePropertiesWdgt.h
)
list(APPEND _HeadersWidgetsGraphObjsConnectionsConnectionLine
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/Connections/ConnectionLine/ZSDrawGraphObjConnectionLineGeometryModel.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/Connections/ConnectionLine/ZSDrawGraphObjConnectionLineGeometryPropertiesWdgt.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/Connections/ConnectionLine/ZSDrawGraphObjConnectionLineGeometryTableView.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/Connections/ConnectionLine/ZSDrawGraphObjConnectionLinePropertiesDlg.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/Connections/ConnectionLine/ZSDrawGraphObjConnectionLinePropertiesWdgt.h
)
list(APPEND _HeadersWidgetsGraphObjsConnectionsConnectionPoint
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/Connections/ConnectionPoint/ZSDrawGraphObjConnectionPointGeometryModel.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/Connections/ConnectionPoint/ZSDrawGraphObjConnectionPointGeometryPropertiesWdgt.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/Connections/ConnectionPoint/ZSDrawGraphObjConnectionPointPropertiesDlg.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/Connections/ConnectionPoint/ZSDrawGraphObjConnectionPointPropertiesWdgt.h
)
list(APPEND _HeadersWidgetsGraphObjsConnections
    ${_HeadersWidgetsGraphObjsConnectionsConnectionLine}
    ${_HeadersWidgetsGraphObjsConnectionsConnectionPoint}
)
list(APPEND _HeadersWidgetsGraphObjsStandardShapesEllipse
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Ellipse/ZSDrawGraphObjEllipseGeometryModel.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Ellipse/ZSDrawGraphObjEllipseGeometryPropertiesWdgt.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Ellipse/ZSDrawGraphObjEllipsePropertiesDlg.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Ellipse/ZSDrawGraphObjEllipsePropertiesWdgt.h
)
list(APPEND _HeadersWidgetsGraphObjsStandardShapesGroup
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Group/ZSDrawGraphObjGroupGeometryModel.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Group/ZSDrawGraphObjGroupGeometryPropertiesWdgt.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Group/ZSDrawGraphObjGroupPropertiesDlg.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Group/ZSDrawGraphObjGroupPropertiesWdgt.h
)
list(APPEND _HeadersWidgetsGraphObjsStandardShapesLine
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Line/ZSDrawGraphObjLineGeometryEditPropertyDlg.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Line/ZSDrawGraphObjLineGeometryModel.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Line/ZSDrawGraphObjLineGeometryPropertiesWdgt.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Line/ZSDrawGraphObjLinePropertiesDlg.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Line/ZSDrawGraphObjLinePropertiesWdgt.h
)
list(APPEND _HeadersWidgetsGraphObjsStandardShapesPolygon
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Polygon/ZSDrawGraphObjPolygonGeometryModel.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Polygon/ZSDrawGraphObjPolygonGeometryPropertiesWdgt.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Polygon/ZSDrawGraphObjPolygonGeometryTableView.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Polygon/ZSDrawGraphObjPolygonPropertiesDlg.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Polygon/ZSDrawGraphObjPolygonPropertiesWdgt.h
)
list(APPEND _HeadersWidgetsGraphObjsStandardShapesRect
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Rect/ZSDrawGraphObjRectGeometryModel.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Rect/ZSDrawGraphObjRectGeometryPropertiesWdgt.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Rect/ZSDrawGraphObjRectPropertiesDlg.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Rect/ZSDrawGraphObjRectPropertiesWdgt.h
)
list(APPEND _HeadersWidgetsGraphObjsStandardShapesText
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Text/ZSDrawGraphObjTextGeometryModel.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Text/ZSDrawGraphObjTextGeometryPropertiesWdgt.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Text/ZSDrawGraphObjTextPropertiesDlg.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Text/ZSDrawGraphObjTextPropertiesWdgt.h
)
list(APPEND _HeadersWidgetsGraphObjsStandardShapes
    ${_HeadersWidgetsGraphObjsStandardShapesEllipse}
    ${_HeadersWidgetsGraphObjsStandardShapesGroup}
    ${_HeadersWidgetsGraphObjsStandardShapesLine}
    ${_HeadersWidgetsGraphObjsStandardShapesPolygon}
    ${_HeadersWidgetsGraphObjsStandardShapesRect}
    ${_HeadersWidgetsGraphObjsStandardShapesText}
)
list(APPEND _HeadersWidgetsGraphObjs
    ${_HeadersWidgetsGraphObjsCommon}
    ${_HeadersWidgetsGraphObjsConnections}
    ${_HeadersWidgetsGraphObjsStandardShapes}
)

list(APPEND _HeadersWidgetsObjFactories
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/ObjFactories/ZSDrawObjFactoriesModel.h
)

list(APPEND _HeadersWidgetsTreeView
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/TreeView/ZSDrawGraphObjsTreeModel.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/TreeView/ZSDrawGraphObjsTreeView.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/TreeView/ZSDrawGraphObjsTreeWdgt.h
    ${_HeadersPath}/${PROJECT_NAME}/Widgets/TreeView/ZSDrawGraphObjsWdgt.h
)

list(APPEND _Headers
    ${_HeadersCommon}
    ${_HeadersDrawing}
    ${_HeadersDrawingGraphObjs}
    ${_HeadersDrawingObjFactories}
    ${_HeadersWidgetsDrawing}
    ${_HeadersWidgetsGraphObjFormat}
    ${_HeadersWidgetsGraphObjs}
    ${_HeadersWidgetsObjFactories}
    ${_HeadersWidgetsTreeView}
)

list(APPEND _SourcesCommon
    ${_SourcesPath}/${PROJECT_NAME}/Common/ZSDrawAux.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Common/ZSDrawCommon.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Common/ZSDrawDllMain.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Common/ZSDrawGridSettings.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Common/ZSDrawingSize.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Common/ZSDrawMsg.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Common/ZSDrawPhysValLine.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Common/ZSDrawPhysValPoint.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Common/ZSDrawPhysValPolygon.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Common/ZSDrawPhysValRect.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Common/ZSDrawPhysValShape.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Common/ZSDrawPhysValSize.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Common/ZSDrawSettings.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Common/ZSDrawUnits.cpp
)

list(APPEND _SourcesDrawingGraphObjs
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphicsTextItem.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObj.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjConnectionLine.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjConnectionPoint.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjEllipse.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjGroup.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjLabel.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjLabelGeometryAngle.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjLabelGeometryDX.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjLabelGeometryDY.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjLabelGeometryHeight.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjLabelGeometryLength.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjLabelGeometryPosition.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjLabelGeometryWidth.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjLine.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjPixmap.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjPolygon.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjRect.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjSelectionPoint.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/GraphObjs/ZSDrawGraphObjText.cpp
)

list(APPEND _SourcesDrawingObjFactories
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactories.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactory.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactoryConnectionLine.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactoryConnectionPoint.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactoryEllipse.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactoryGroup.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactoryLine.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactoryPixmap.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactoryPolygon.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactoryPolyline.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactoryRect.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/ObjFactories/ZSDrawObjFactoryText.cpp
)

list(APPEND _SourcesDrawing
    ${_SourcesPath}/${PROJECT_NAME}/Drawing/ZSDrawingScene.cpp
)

list(APPEND _SourcesWidgetsDrawing
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/Drawing/ZSDrawGridLabels.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/Drawing/ZSDrawingView.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/Drawing/ZSDrawingViewDrawSettingsDlg.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/Drawing/ZSDrawingViewDrawSettingsWdgt.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/Drawing/ZSDrawingViewPropertiesDlg.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/Drawing/ZSDrawingViewPropertiesWdgt.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/Drawing/ZSDrawingWidget.cpp
)

list(APPEND _SourcesWidgetsGraphObjFormat
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjFormat/ZSDrawDlgFormatGraphObjs.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjFormat/ZSDrawWdgtFormatGraphObjs.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjFormat/ZSDrawWdgtFormatGraphObjsFillStyle.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjFormat/ZSDrawWdgtFormatGraphObjsGeometry.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjFormat/ZSDrawWdgtFormatGraphObjsLineStyle.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjFormat/ZSDrawWdgtFormatGraphObjsLabels.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjFormat/ZSDrawWdgtFormatGraphObjsLabelVisibilities.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjFormat/ZSDrawWdgtFormatGraphObjsText.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjFormat/ZSDrawWdgtFormatGraphObjsTextStyle.cpp
)

list(APPEND _SourcesWidgetsGraphObjsCommon
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjFillStylePropertiesWdgt.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjGridStylePropertiesWdgt.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjLabelsModel.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjLabelsPropertiesWdgt.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjLineStylePropertiesWdgt.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjPaintOptionsModel.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjPaintOptionsPropertiesWdgt.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjPropertiesAbstractWdgt.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjsPropertiesWdgtStack.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjStackingOrderPropertiesWdgt.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/Common/ZSDrawGraphObjTextStylePropertiesWdgt.cpp
)
list(APPEND _SourcesWidgetsGraphObjsConnectionsConnectionLine
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/Connections/ConnectionLine/ZSDrawGraphObjConnectionLineGeometryModel.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/Connections/ConnectionLine/ZSDrawGraphObjConnectionLineGeometryPropertiesWdgt.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/Connections/ConnectionLine/ZSDrawGraphObjConnectionLineGeometryTableView.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/Connections/ConnectionLine/ZSDrawGraphObjConnectionLinePropertiesDlg.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/Connections/ConnectionLine/ZSDrawGraphObjConnectionLinePropertiesWdgt.cpp
)
list(APPEND _SourcesWidgetsGraphObjsConnectionsConnectionPoint
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/Connections/ConnectionPoint/ZSDrawGraphObjConnectionPointGeometryModel.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/Connections/ConnectionPoint/ZSDrawGraphObjConnectionPointGeometryPropertiesWdgt.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/Connections/ConnectionPoint/ZSDrawGraphObjConnectionPointPropertiesDlg.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/Connections/ConnectionPoint/ZSDrawGraphObjConnectionPointPropertiesWdgt.cpp
)
list(APPEND _SourcesWidgetsGraphObjsConnections
    ${_SourcesWidgetsGraphObjsConnectionsConnectionLine}
    ${_SourcesWidgetsGraphObjsConnectionsConnectionPoint}
)
list(APPEND _SourcesWidgetsGraphObjsStandardShapesEllipse
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Ellipse/ZSDrawGraphObjEllipseGeometryModel.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Ellipse/ZSDrawGraphObjEllipseGeometryPropertiesWdgt.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Ellipse/ZSDrawGraphObjEllipsePropertiesDlg.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Ellipse/ZSDrawGraphObjEllipsePropertiesWdgt.cpp
)
list(APPEND _SourcesWidgetsGraphObjsStandardShapesGroup
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Group/ZSDrawGraphObjGroupGeometryModel.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Group/ZSDrawGraphObjGroupGeometryPropertiesWdgt.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Group/ZSDrawGraphObjGroupPropertiesDlg.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Group/ZSDrawGraphObjGroupPropertiesWdgt.cpp
)
list(APPEND _SourcesWidgetsGraphObjsStandardShapesLine
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Line/ZSDrawGraphObjLineGeometryEditPropertyDlg.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Line/ZSDrawGraphObjLineGeometryModel.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Line/ZSDrawGraphObjLineGeometryPropertiesWdgt.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Line/ZSDrawGraphObjLinePropertiesDlg.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Line/ZSDrawGraphObjLinePropertiesWdgt.cpp
)
list(APPEND _SourcesWidgetsGraphObjsStandardShapesPolygon
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Polygon/ZSDrawGraphObjPolygonGeometryModel.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Polygon/ZSDrawGraphObjPolygonGeometryPropertiesWdgt.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Polygon/ZSDrawGraphObjPolygonGeometryTableView.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Polygon/ZSDrawGraphObjPolygonPropertiesDlg.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Polygon/ZSDrawGraphObjPolygonPropertiesWdgt.cpp
)
list(APPEND _SourcesWidgetsGraphObjsStandardShapesRect
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Rect/ZSDrawGraphObjRectGeometryModel.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Rect/ZSDrawGraphObjRectGeometryPropertiesWdgt.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Rect/ZSDrawGraphObjRectPropertiesDlg.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Rect/ZSDrawGraphObjRectPropertiesWdgt.cpp
)
list(APPEND _SourcesWidgetsGraphObjsStandardShapesText
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Text/ZSDrawGraphObjTextGeometryModel.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Text/ZSDrawGraphObjTextGeometryPropertiesWdgt.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Text/ZSDrawGraphObjTextPropertiesDlg.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/GraphObjs/StandardShapes/Text/ZSDrawGraphObjTextPropertiesWdgt.cpp
)
list(APPEND _SourcesWidgetsGraphObjsStandardShapes
    ${_SourcesWidgetsGraphObjsStandardShapesEllipse}
    ${_SourcesWidgetsGraphObjsStandardShapesGroup}
    ${_SourcesWidgetsGraphObjsStandardShapesLine}
    ${_SourcesWidgetsGraphObjsStandardShapesPolygon}
    ${_SourcesWidgetsGraphObjsStandardShapesRect}
    ${_SourcesWidgetsGraphObjsStandardShapesText}
)
list(APPEND _SourcesWidgetsGraphObjs
    ${_SourcesWidgetsGraphObjsCommon}
    ${_SourcesWidgetsGraphObjsConnections}
    ${_SourcesWidgetsGraphObjsStandardShapes}
)

list(APPEND _SourcesWidgetsObjFactories
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/ObjFactories/ZSDrawObjFactoriesModel.cpp
)

list(APPEND _SourcesWidgetsTreeView
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/TreeView/ZSDrawGraphObjsTreeModel.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/TreeView/ZSDrawGraphObjsTreeView.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/TreeView/ZSDrawGraphObjsTreeWdgt.cpp
    ${_SourcesPath}/${PROJECT_NAME}/Widgets/TreeView/ZSDrawGraphObjsWdgt.cpp
)

list(APPEND _Sources
    ${_SourcesCommon}
    ${_SourcesDrawing}
    ${_SourcesDrawingGraphObjs}
    ${_SourcesDrawingObjFactories}
    ${_SourcesWidgetsDrawing}
    ${_SourcesWidgetsGraphObjFormat}
    ${_SourcesWidgetsGraphObjs}
    ${_SourcesWidgetsObjFactories}
    ${_SourcesWidgetsTreeView}
)

list(APPEND _Resources
    ${_ResourcesPath}/${PROJECT_NAME}/${PROJECT_NAME}.qrc
)

list(APPEND _Images
    ${_ResourcesPath}/${PROJECT_NAME}/Images/CursorPin16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/CursorPin32x32.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/CursorRotateFree16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/CursorSelect16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/DrawSettingsBrushStyle16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/DrawSettingsGeometry16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/DrawSettingsGridStyle16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/DrawSettingsLineStyle16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/DrawSettingsTextStyle16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/DrawToolMirrorHorizontal16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/DrawToolMirrorVertical16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/DrawToolRotateLeftBy90Degrees16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/DrawToolRotateRightBy90Degrees16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/EditGroup16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/EditUngroup16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/FormatGraphObj16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/FormatGraphObjDeletePoint16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/FormatGraphObjModifyPoints16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/GraphObjConnectionLine16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/GraphObjConnectionPoint16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/GraphObjEllipse16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/GraphObjLabel16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/GraphObjLine16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/GraphObjPixmap16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/GraphObjPolygon16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/GraphObjPolyline16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/GraphObjRect16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/GraphObjSelectionPoint16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/GraphObjText16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/PageSetup16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/Key16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/Pen16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/Refresh16x16.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/Refresh24x24.png
    ${_ResourcesPath}/${PROJECT_NAME}/Images/Refresh32x32.png
)

if(WIN32)
    # Add version info as meta information to Dll.
    set(_Resources ${_Resources} ${_ResourcesPath}/ZSSys/ZSSysVersion.rc)
endif()

# Got to create the following target name:
# (ProjectName)Qt$(QT_VERSION_MAJOR)$(QT_LIBINFIX)[d]
# e.g.: "ZSDrawQt5d", "ZSDrawQt5Swpd"
set(TargetOutputName ${PROJECT_NAME}Qt${QT_VERSION_MAJOR}${QT_LIBINFIX})
if(CMAKE_BUILD_TYPE MATCHES Debug)
    set(TargetOutputName ${TargetOutputName}d)
endif()
message(STATUS "TargetOutputName: ${TargetOutputName}")

add_library(${PROJECT_NAME} SHARED ${_Headers} ${_Sources} ${_Resources} ${_ImageFiles})

set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME ${TargetOutputName})
set_target_properties(${PROJECT_NAME} PROPERTIES FOLDER Libs)

source_group("Header Files/Common" FILES ${_HeadersCommon})
source_group("Header Files/Drawing/GraphObjs" FILES ${_HeadersDrawingGraphObjs})
source_group("Header Files/Drawing/ObjFactories" FILES ${_HeadersDrawingObjFactories})
source_group("Header Files/Drawing" FILES ${_HeadersDrawing})
source_group("Header Files/Widgets/Drawing" FILES ${_HeadersWidgetsDrawing})
source_group("Header Files/Widgets/GraphObjFormat" FILES ${_HeadersWidgetsGraphObjFormat})
source_group("Header Files/Widgets/GraphObjs/Common" FILES ${_HeadersWidgetsGraphObjsCommon})
source_group("Header Files/Widgets/GraphObjs/Connections/ConnectionLine" FILES ${_HeadersWidgetsGraphObjsConnectionsConnectionLine})
source_group("Header Files/Widgets/GraphObjs/Connections/ConnectionPoint" FILES ${_HeadersWidgetsGraphObjsConnectionsConnectionPoint})
source_group("Header Files/Widgets/GraphObjs/StandardShapes/Ellipse" FILES ${_HeadersWidgetsGraphObjsStandardShapesEllipse})
source_group("Header Files/Widgets/GraphObjs/StandardShapes/Group" FILES ${_HeadersWidgetsGraphObjsStandardShapesGroup})
source_group("Header Files/Widgets/GraphObjs/StandardShapes/Line" FILES ${_HeadersWidgetsGraphObjsStandardShapesLine})
source_group("Header Files/Widgets/GraphObjs/StandardShapes/Polygon" FILES ${_HeadersWidgetsGraphObjsStandardShapesPolygon})
source_group("Header Files/Widgets/GraphObjs/StandardShapes/Rect" FILES ${_HeadersWidgetsGraphObjsStandardShapesRect})
source_group("Header Files/Widgets/GraphObjs/StandardShapes/Text" FILES ${_HeadersWidgetsGraphObjsStandardShapesText})
source_group("Header Files/Widgets/ObjFactories" FILES ${_HeadersWidgetsObjFactories})
source_group("Header Files/Widgets/TreeView" FILES ${_HeadersWidgetsTreeView})
source_group("Source Files/Common" FILES ${_SourcesCommon})
source_group("Source Files/Drawing/GraphObjs" FILES ${_SourcesDrawingGraphObjs})
source_group("Source Files/Drawing/ObjFactories" FILES ${_SourcesDrawingObjFactories})
source_group("Source Files/Drawing" FILES ${_SourcesDrawing})
source_group("Source Files/Widgets/Drawing" FILES ${_SourcesWidgetsDrawing})
source_group("Source Files/Widgets/GraphObjFormat" FILES ${_SourcesWidgetsGraphObjFormat})
source_group("Source Files/Widgets/GraphObjs/Common" FILES ${_SourcesWidgetsGraphObjsCommon})
source_group("Source Files/Widgets/GraphObjs/Connections/ConnectionLine" FILES ${_SourcesWidgetsGraphObjsConnectionsConnectionLine})
source_group("Source Files/Widgets/GraphObjs/Connections/ConnectionPoint" FILES ${_SourcesWidgetsGraphObjsConnectionsConnectionPoint})
source_group("Source Files/Widgets/GraphObjs/StandardShapes/Ellipse" FILES ${_SourcesWidgetsGraphObjsStandardShapesEllipse})
source_group("Source Files/Widgets/GraphObjs/StandardShapes/Group" FILES ${_SourcesWidgetsGraphObjsStandardShapesGroup})
source_group("Source Files/Widgets/GraphObjs/StandardShapes/Line" FILES ${_SourcesWidgetsGraphObjsStandardShapesLine})
source_group("Source Files/Widgets/GraphObjs/StandardShapes/Polygon" FILES ${_SourcesWidgetsGraphObjsStandardShapesPolygon})
source_group("Source Files/Widgets/GraphObjs/StandardShapes/Rect" FILES ${_SourcesWidgetsGraphObjsStandardShapesRect})
source_group("Source Files/Widgets/GraphObjs/StandardShapes/Text" FILES ${_SourcesWidgetsGraphObjsStandardShapesText})
source_group("Source Files/Widgets/ObjFactories" FILES ${_SourcesWidgetsObjFactories})
source_group("Source Files/Widgets/TreeView" FILES ${_SourcesWidgetsTreeView})
source_group("Resource Files" FILES ${_Resources})
source_group("Image Files" FILES ${_Images})

target_compile_definitions(${PROJECT_NAME} PRIVATE ZSDRAWDLL_EXPORTS)

set(_Libs ZSSysGUI ZSIpcTraceGUI ZSPhysValGUI)

target_link_libraries(${PROJECT_NAME} PUBLIC ${_Libs})

include(GNUInstallDirs)

install(TARGETS ${PROJECT_NAME} EXPORT ${CMAKE_PROJECT_NAME}Targets
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION .
    INCLUDES DESTINATION include)

install(FILES ${_Headers}
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME}"
    COMPONENT Devel)

message(STATUS "")
message(STATUS "<- ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "---------------------------------------------------------------------------------------------")
message(STATUS "")
