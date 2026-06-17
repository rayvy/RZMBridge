#pragma once

#include <QString>
#include <QVector>

struct DocumentNode
{
    int id = 0;
    QString name;
    QVector<int> children;
};

class DocumentModel
{
public:
    void reset();
    void setTitle(QString title);
    void addNode(const DocumentNode& node);

    const QString& title() const;
    const QVector<DocumentNode>& nodes() const;

private:
    QString m_title;
    QVector<DocumentNode> m_nodes;
};

