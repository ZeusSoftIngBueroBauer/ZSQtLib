@page _PAGE_Apps_Products_Draw ZSDraw

In File ZSDraw.md: User manual of the ZSDraw application

ZSDraw is a drawing application. It lets you draw lines, rectangles, ellipses,
polylines, polygons and texts, connect objects with connection points and lines,
and save the drawing as an XML file or as an image.

[TOC]

# Starting the application

When ZSDraw is started without arguments, a dialog with the most recently used
files is shown first.

- Select a file in the dialog to open that drawing.
- Cancel the dialog to start with an empty drawing.

## Command line arguments

Arguments are passed as `Name=Value` pairs. Argument names are not case sensitive.

| Argument          | Description |
|-------------------|-------------|
| `Style=<name>`    | Qt widget style used by the application. The default is `Fusion`. If the style is not available, the current style is kept and an entry is written to the error log. |
| `Test`            | Starts the application in test mode. The dialog with the last used files is skipped and the test dialog is shown. |
| `ConvertXmlToPng` | Converts a drawing to a PNG image without showing a window and then exits. Requires `XmlFile`. |
| `XmlFile=<name>`  | Drawing file to be converted. The extension `.xml` is appended if missing. |
| `PngFile=<name>`  | Image file to be created. If omitted, the name of the XML file is used. The extension `.png` is appended if missing. |

Example:

    ZSDraw ConvertXmlToPng XmlFile=MyDrawing PngFile=MyDrawing

The exit code is `0` if the conversion succeeded and `-1` if an argument is
invalid, the XML file does not exist or the conversion failed. Errors are written
to the standard error output.

# The main window

The main window consists of the following parts:

- **Menu bar** and **tool bars** with the actions described below.
- **Drawing area** in the center. The drawing is shown here.
- **Tool Box** (left dock widget) listing the available object factories, i.e. the
  object types you can draw. The tool box can be hidden and shown again with the
  View menu.
- **Graphical Objects** (right dock widget) listing the objects of the drawing.
- **Status bar** at the bottom.

The dock widgets and tool bars can be moved. The window size, position and the
arrangement of the dock widgets and tool bars are saved when the application is
closed and restored on the next start.

# Working with files

The file actions are in the **File** menu and in the **File Operations** tool bar.

| Action        | Description |
|---------------|-------------|
| New           | Clears the drawing and starts a new, unnamed drawing. |
| Open          | Opens a drawing from an XML file. The current drawing is cleared before the file is loaded. |
| Save          | Saves the drawing to the current file. If the drawing has no file yet, **Save As** is used. |
| Save As       | Saves the drawing under a new name. See the file formats below. |
| Page Setup    | Opens the dialog to set the properties of the drawing (size and grid). |
| Last Used Files | Submenu listing up to 10 recently used files. Select an entry to open the file. The file currently open is disabled. |
| Quit          | Closes the application. |

The title of the main window shows the application name and the path of the
current file. A drawing which has not been saved yet is shown as *Unnamed*.

## File formats

Drawings can be saved as:

- **XML** (`*.xml`): the drawing itself. Only this format can be opened again.
- **Image** (`*.png`, `*.jpg`, `*.bmp`): the rendered drawing. Images cannot be
  loaded back into ZSDraw.

## Unsaved changes

If the drawing has been modified and you close the application, you are asked
whether to save your changes. Select **Save** to save, **No** to discard the
changes or **Cancel** to return to the drawing.

## Missing files

If a file from the list of last used files no longer exists, a message is shown.
You can then remove the file from the list.

# Drawing objects

The **Draw** menu and the corresponding tool bars contain the drawing tools.
Only one tool can be active at a time. Selecting another tool deselects the
previous one. Selecting the active tool again deactivates it.

## Standard shapes

| Tool     | Draws |
|----------|-------|
| Line     | Lines |
| Rectangle | Rectangles |
| Ellipse  | Ellipses |
| Polyline | Open lines made of several segments |
| Polygon  | Closed shapes made of several segments |
| Text     | Text objects |

## Connections

| Tool             | Draws |
|------------------|-------|
| Connection Point | Connection points to which connection lines can be attached |
| Connection Line  | Lines connecting connection points |

## Objects from the tool box

Besides the tool bar actions, the **Tool Box** lists all registered object
factories, including those provided by plugins. Objects can be created from the
tool box by drag and drop. Selecting an entry in the tool box deactivates the
current drawing tool.

## Draw settings

The **Draw - Settings** menu opens the dialog with the settings used for new
objects:

- **Line**: line style (pen)
- **Fill**: fill style (brush)
- **Text**: text style

The icons of these actions show the currently selected colors.

# Editing objects

The **Edit** menu and the edit tool bars contain the following actions.

| Action  | Description |
|---------|-------------|
| Select  | Deactivates the drawing tool so that objects can be selected. This tool is active by default. The action is available once the drawing contains objects. |
| Group   | Combines the selected objects into a group. Available if two or more objects are selected. |
| Ungroup | Dissolves the selected group. Available if exactly one group is selected. |
| Rotate Left / Right | Rotates objects by the angle entered next to the action. Not yet available. |
| Mirror Vertical / Horizontal | Mirrors objects. Not yet supported. A message is shown. |

The **Graphical Objects** dock widget lists the objects of the drawing and helps
you find and select objects.

# Zoom

The **View** menu and the **View** tool bar contain:

- **Zoom In** and **Zoom Out**: step through the zoom factors 1, 2, 5, 10, 25, 50,
  100, 250, 500, 1000, 2500 and 5000 %. Above 5000 %, the factor is doubled, up
  to a maximum of 10000 %.
- **Zoom factor field**: enter a zoom factor in percent between 1 and 10000 and
  confirm with Enter.

The default zoom factor is 100 %.

# Status bar

From left to right, the status bar shows:

- Size of the main window in pixels
- Rectangle of the drawing scene in pixels
- Size of the drawing in the metric unit of the drawing (e.g. mm)
- Mouse position in the drawing in pixels
- Mouse position in the drawing in metric units
- **Errors** indicator (right). It is only visible if the error log contains
  entries. The icon shows the highest severity and the tool tip lists the number
  of entries per severity. Double-click the indicator to open the error log.

# Debug menu

The **Debug** menu contains tools for diagnosing the application.

| Entry               | Description |
|---------------------|-------------|
| Error Log           | Shows the error log. |
| Units               | Shows the physical units known to the application. |
| Trace Server        | Opens the dialog to configure the method trace server. |
| Trace Admin Objects | Shows the tree of the trace admin objects. |
| Subsystem Test      | Opens the test dialog. Only available in test mode (`Test` argument). |

# Info menu

The **Info** menu shows the version of the application. A debug build is marked
with *(Debug)*.

# Plugins

ZSDraw loads plugins from the directory `plugins/zsdraw` below the directory of
the executable. A plugin must implement the draw plugin interface and provides
additional object factories, which then appear in the tool box. Plugins which
cannot be loaded or which do not implement the interface are skipped and an entry
is written to the error log.



