#include "DocumentModel.hpp"

void DocumentModel::reset()
{
    m_title.clear();
    m_nodes.clear();
}

void DocumentModel::setTitle(QString title)
{
    m_title = std::move(title);
}

void DocumentModel::addNode(const DocumentNode& node)
{
    m_nodes.push_back(node);
}

const QString& DocumentModel::title() const
{
    return m_title;
}

const QVector<DocumentNode>& DocumentModel::nodes() const
{
    return m_nodes;
}

