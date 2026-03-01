// This class
#include "hidmanagertreemodel.h"

#include "hidaction.h"



class TreeItem {
public:
    explicit TreeItem(const QList<QVariant> &data, TreeItem *parent = nullptr)
        : _children(), _data(data), _parent(parent) {child_num59=child_num60=child_num61=0;}

    ~TreeItem() { qDeleteAll(_children); }

    void          appendChild(TreeItem *child) { _children.append(child); }

    void          clear()               { _children.clear(); }
    TreeItem*     child(int row)        { return _children.value(row); }
    int           childCount() const    { return _children.count(); }
    int           columnCount() const   { return 3; /*return _data.count();*/ }
    QVariant      data(int column) const{ return _data.value(column); }
    int           row() const           { if(_parent) return _parent->_children.indexOf( const_cast<TreeItem*>(this) ); return 0x0; }
    TreeItem*     parent()              { return _parent;  }

    int           child_num59, child_num60, child_num61;
private:
    QList<TreeItem*>    _children;
    QList<QVariant>     _data;
    TreeItem*           _parent;
};


/*********************************************************************************
 *
 *        HidManagerTreeModel
 *
 ********************************************************************************/



HidManagerTreeModel::HidManagerTreeModel(HidManager *hidmanager, QObject *parent)
    : _hm(hidmanager) {

    assert(_hm);

    QList<QVariant>   root_data;
    root_data << "Hidname" << "Description" << "Binding";

    _root = new TreeItem( root_data );
//    qDebug() << _root->data(0).toString();
}


HidManagerTreeModel::~HidManagerTreeModel() {
    delete _root;
}



QModelIndex HidManagerTreeModel::index(int row, int column, const QModelIndex &parent) const {
    if (!hasIndex(row, column, parent))
        return QModelIndex();

    TreeItem* parent_item = parent.isValid() ? static_cast<TreeItem*>(parent.internalPointer()) : _root;
    TreeItem* child_item = parent_item->child(row);
    return child_item ? createIndex(row, column, child_item) : QModelIndex();
}


QModelIndex HidManagerTreeModel::parent(const QModelIndex &child) const {

    if (!child.isValid())
        return QModelIndex();

    TreeItem *child_item = static_cast<TreeItem*>(child.internalPointer());
    TreeItem *parent_item = child_item->parent();

    if (parent_item == _root)
        return QModelIndex();

    return createIndex(parent_item->row(), 0, parent_item);
}


int HidManagerTreeModel::rowCount(const QModelIndex &parent) const {

    TreeItem *parent_item;
    if (parent.column() > 0)
        return 0;

    if (!parent.isValid())
        parent_item = _root;
    else
        parent_item = static_cast<TreeItem*>(parent.internalPointer());

    return parent_item->childCount();
}

int HidManagerTreeModel::columnCount(const QModelIndex &parent) const {

    if(parent.isValid())
        return static_cast<TreeItem*>(parent.internalPointer())->columnCount();
    else
        return _root->columnCount();
}

// QVariant HidManagerTreeModel::data(const QModelIndex &index, int role) const {

// // std::cout << "rollen er: " << role-Qt::UserRole << std::endl;
// // if(role-Qt::UserRole ==3)
//     if (!index.isValid())
//         return QVariant();          // indeksen er ikke satt

//     if ( !(role == Qt::UserRole+1 || role == Qt::UserRole+2 || role == Qt::UserRole+3 ) )
//         return QVariant( "no");     // indeksen er ikke av de vi skal ha

//     TreeItem *item = static_cast<TreeItem*>(index.internalPointer());
//     qDebug() << "rolle: " << role-257 << " " << (item->data(role-257)).toString();

//     switch( role ) {
//     case Qt::UserRole+1:
//         return item->data(0);
//     case Qt::UserRole+2:
//         return item->data(1);
//     case Qt::UserRole+3:
//         return item->data(2);
//     }
//     return QVariant();
// }


QVariant HidManagerTreeModel::data(const QModelIndex &index, int role) const {

    static bool dbl259, dbl260, dbl261;

    if (!index.isValid())
        return QVariant();

    TreeItem *item = static_cast<TreeItem*>(index.internalPointer());

    switch (role) {
    case Roles::TypeRole:           // 257
        return item->data(0);                   // Type
    case Roles::HidsRole:           // 258
    {
        dbl259 = dbl260 = dbl261 = false;
        item->child_num59 = item->child_num61 = 0; item->child_num60 = 0;
        QVariantList children;
        for (int i = 0; i < item->childCount(); ++i)
            children.append(QVariant::fromValue(item->child(i)));
        return children;            // Returner barna som en QVariantList for QML
    }
    case Roles::HidRole:            // 259
    {
        if(item->child_num59 == item->childCount()) item->child_num59 = 0;
        int ch_num = item->child_num59;
        if(dbl259) item->child_num59++;
        dbl259 = !dbl259;
        return item->child(ch_num)->data(0);    // HID-navn
    }
    case Roles::BindingRole:        // 260
    {
        if(item->child_num60 == item->childCount()) item->child_num60 = 0;
        int ch_num = item->child_num60;
        if(dbl260) item->child_num60++;
        dbl260 = !dbl260;
        return item->child(ch_num)->data(2);    // Binding
    }
    case Roles::DescriptionRole:    // 261
    {
        if(item->child_num61 == item->childCount()) item->child_num61 = 0;
        int ch_num = item->child_num61;
        if(dbl261) item->child_num61++;
        dbl261 = !dbl261;
        return item->child(ch_num)->data(1);    // Beskrivelse
        }
    default:                     return QVariant();
    }
}



Qt::ItemFlags HidManagerTreeModel::flags(const QModelIndex &index) const {

    return QAbstractItemModel::flags(index);
}


QVariant HidManagerTreeModel::headerData(int section, Qt::Orientation orientation, int role) const {

    if (orientation == Qt::Horizontal && role == Qt::DisplayRole)
        return _root->data(section);

    return QVariant();
}


void HidManagerTreeModel::update(const HidManager::HidActions &a,const HidManager::HidBindings &b) {
    _hb = b;
    _data.clear();
    for( auto ha_itr = a.begin(); ha_itr != a.end(); ++ha_itr ) {

        HidEntryInfoList heil;
        heil.append((*ha_itr)->getName());
        heil.append((*ha_itr)->getDescription());
        heil.append(
            [=]() {
                auto itr = std::find_if(b.begin(), b.end(), HidBindingCompare( (*ha_itr)->getIdentifier() ));
                return itr != b.end() ? itr->getHidBindingText() : "";
            }()
            );
        heil.append((*ha_itr)->getIdentifier());

        HidEntryMap entry_map = _data.value( (*ha_itr)->getGroup() );
        entry_map[(*ha_itr)->getName()] = heil;
        _data[(*ha_itr)->getGroup()]    = entry_map;
    }


    // THIS - can/should be optimized in such a way that model shouldn't be reset
    //        and tree shouldn't be cleared but updated instead.

    beginResetModel();
    _root->clear();

    // Groups
    HidGroupMap::iterator g_itr = _data.begin();
    while( g_itr !=  _data.end() ) {

        QString group_name = g_itr.key();
        HidEntryMap entry_map = g_itr.value();

        QList<QVariant> group_data;
        group_data << group_name;
        TreeItem *group_item = new TreeItem(group_data,_root);
        _root->appendChild( group_item );

        HidEntryMap::iterator e_itr = entry_map.begin();
        while( e_itr != entry_map.end() ) {
            //      QString entry_name = e_itr.key();
            HidEntryInfoList entry_info = e_itr.value();

            QList<QVariant> entry_data;
            HidEntryInfoList::iterator ei_itr = entry_info.begin();
            //      for( int i = 0; i < 2 && ei_itr != entry_info.end(); ++i, ++ei_itr ) {
            for( ; ei_itr != entry_info.end(); ++ei_itr ) {
                entry_data.append( QVariant(*ei_itr) );
            }

            group_item->appendChild( new TreeItem( entry_data, group_item ) );
            ++e_itr;
        }
        ++g_itr;
    }
    endResetModel();
}




QHash<int, QByteArray> HidManagerTreeModel::roleNames() const {
    QHash<int, QByteArray> roles;
    roles[Qt::DisplayRole] = "display";
    roles[Roles::TypeRole] = "type";
    roles[Roles::HidsRole] = "hids";
    roles[Roles::HidRole]  = "hidname";
    roles[Roles::BindingRole] = "binding";
    roles[Roles::DescriptionRole] = "description";
    return roles;
}
