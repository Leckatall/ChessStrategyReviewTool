//
// Created by Lecka on 20/09/2025.
//

#include "qt_serialization.h"

#include <qdatetime.h>

#include "repertoire/repertoire.h"
#include <qchronotimer.h>

#define IMPLEMENT_QT_SERIALIZATION(Type, name) \
template<> \
QDataStream& Serializer<Type>::serialize(QDataStream& stream, const Type& name)

#define IMPLEMENT_QT_DESERIALIZATION(Type, name) \
template<> \
QDataStream& Serializer<Type>::deserialize(QDataStream& stream, Type& name)

#define IMPLEMENT_QT_CONTAINER_SERIALIZATION(ContainerType, ValueType) \
template<> \
QDataStream &operator<<(QDataStream &stream, const ContainerType<ValueType> &container) { \
    stream << static_cast<quint32>(container.size()); \
    for (const auto &item : container) { \
        stream << item; \
    } \
    return stream; \
} \
template<> \
QDataStream &operator>>(QDataStream &stream, ContainerType<ValueType> &container) { \
    quint32 size; \
    stream >> size; \
    container.clear(); \
    container.reserve(size); \
    for (quint32 i = 0; i < size; ++i) { \
        ValueType item; \
        stream >> item; \
        container.append(item); \
    } \
    return stream; \
}


using namespace csrt::domain;

namespace csrt::data {
    template<typename T>
    QDataStream &Serializer<T>::
    serialize(QDataStream &stream, const T &value) {
        static_assert(sizeof(T) == 0, "Serialization not implemented for this type");
        return stream;
    }

    template<typename T>
    QDataStream &Serializer<T>::deserialize(QDataStream &stream, T &obj) {
        static_assert(sizeof(T) == 0, "Deserialization not implemented for this type");
        return stream;
    }

    IMPLEMENT_QT_SERIALIZATION(domain::Header, header) {
        stream << QString::fromStdString(header.name)
                << static_cast<qint8>(header.forWhite)
                << QString::fromStdString(header.description)
                << QString::fromStdString(header.author)
                << QDateTime::fromStdTimePoint(header.createdAt);

        return stream;
    }

    IMPLEMENT_QT_DESERIALIZATION(domain::Header, header) {
        QString name, description, author;
        QDateTime createdAt;
        qint8 forWhite;
        stream >> name >> forWhite >> description >> author >> createdAt;
        header.name = name.toStdString();
        header.forWhite = forWhite != 0;
        header.description = description.toStdString();
        header.author = author.toStdString();
        header.createdAt = std::chrono::time_point<std::chrono::system_clock, std::chrono::seconds>(std::chrono::sys_seconds::duration{createdAt.toSecsSinceEpoch()});
        return stream;
    }

    IMPLEMENT_QT_SERIALIZATION(PositionStats, stats) {
        stream << stats.games
                << stats.whiteWins
                << stats.draws
                << stats.blackWins;
        return stream;
    }

    IMPLEMENT_QT_DESERIALIZATION(PositionStats, stats) {
        stream >> stats.games >> stats.whiteWins >> stats.draws >> stats.blackWins;
        return stream;
    }

    IMPLEMENT_QT_SERIALIZATION(MoveEdge, moveEdge) {
        stream << QString::fromStdString(moveEdge.uci)
                << QString::fromStdString(moveEdge.target.fen())
                << QString::fromStdString(moveEdge.comment ? moveEdge.comment.value() : "");
        return stream;
    }

    IMPLEMENT_QT_DESERIALIZATION(MoveEdge, moveEdge) {
        QString uci, targetFen, comment;
        stream >> uci >> targetFen >> comment;
        moveEdge.uci = UCIMove(uci.toStdString());
        moveEdge.target = PositionKey(targetFen.toStdString());
        moveEdge.comment = comment.toStdString();
        return stream;
    }

    IMPLEMENT_QT_CONTAINER_SERIALIZATION(QVector, MoveEdge)

    IMPLEMENT_QT_SERIALIZATION(PositionNode, node) {
        QList<MoveEdge> qEdges;
        qEdges.reserve(node.edges.size());
        for (const auto &edge: node.edges) {
            qEdges.append(edge);
        }
        stream << QString::fromStdString(node.getFen())
                << node.stats
                << qEdges;
        return stream;
    }

    IMPLEMENT_QT_DESERIALIZATION(PositionNode, node) {
        QString fen;
        PositionStats stats;
        QList<MoveEdge> qtEdges;
        stream >> fen >> stats >> qtEdges;
        node.key = PositionKey(fen.toStdString());
        node.stats = stats;
        node.edges.clear();
        node.edges.reserve(qtEdges.size());
        return stream;
    }

    IMPLEMENT_QT_CONTAINER_SERIALIZATION(QVector, PositionNode)

    IMPLEMENT_QT_SERIALIZATION(PositionGraph, graph) {
        QList<PositionNode> qNodes;
        qNodes.reserve(graph.nodeCount());
        for (const auto &node: graph.getNodes()) {
            qNodes.append(node);
        }
        stream << qNodes
                << QString::fromStdString(graph.getRootKey().fen());
        return stream;
    }

    IMPLEMENT_QT_DESERIALIZATION(PositionGraph, graph) {
        QList<PositionNode> nodes;
        QString rootFen;
        stream >> nodes >> rootFen;
        graph = PositionGraph(PositionKey(rootFen.toStdString()));
        for (const auto &node: nodes) {
            graph.addNode(node);
        }
        return stream;
    }

    IMPLEMENT_QT_SERIALIZATION(domain::RepertoireData, repertoireData) {
        stream << repertoireData.header
                << repertoireData.data;
        return stream;
    }

    IMPLEMENT_QT_DESERIALIZATION(domain::RepertoireData, repertoireData) {
        stream >> repertoireData.header >> repertoireData.data;
        return stream;
    }
}
