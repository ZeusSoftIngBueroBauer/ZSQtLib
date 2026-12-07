@page _PAGE_Libs_ZSDraw_Drawing Drawing

The `Drawing` module contains the model classes of the ZSDraw library, i.e.
the classes representing the content of a drawing independently of any
concrete widget used to display or edit it.

- @subpage _PAGE_Libs_ZSDraw_Drawing_GraphObjs
- @subpage _PAGE_Libs_ZSDraw_Drawing_ObjFactories

# Classes and their relationship

The central class of this module is `ZS::Draw::CDrawingScene`. It is derived
from `QGraphicsScene` and additionally from `ZS::System::CIdxTree` (indirectly,
through its internal index tree of graphical objects) so that all graphical
objects of the drawing (instances of `CGraphObj`, see module
`Drawing/GraphObjs`) can be organized hierarchically (e.g. groups containing
other graphical objects) and can be addressed through unique keys and paths,
just like entries of any other index tree in the ZSQtLib (e.g. as used by
`ZSSysGUI::CModelIdxTree`).

`CDrawingScene` is responsible for:

- Creating new graphical objects using the object factories registered at
  `ZS::Draw::CObjFactories` (module `Drawing/ObjFactories`).
- Keeping the graphical objects in its index tree so that they can be
  addressed by name/key and shown in a tree view
  (see `Widgets/TreeView`).
- Managing selection, grouping/ungrouping and connections (connection points
  and connection lines) between graphical objects.
- Serializing and deserializing the drawing to and from XML.
- Emitting the custom drawing events (see module `Common`, `ZSDrawMsg.h`) used
  to notify observers (e.g. the properties widgets of module
  `Widgets/GraphObjs`) about changes of graphical objects.
