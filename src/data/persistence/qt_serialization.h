//
// Created by Lecka on 20/09/2025.
//

#ifndef CHESSREPO_QT_SERIALIZATION_H
#define CHESSREPO_QT_SERIALIZATION_H
#include <qdatastream.h>

#include "types/position/position_graph.h"

#define DECLARE_QT_SERIALIZABLE(Type) \
    template<> \
    inline constexpr bool is_qt_serializable_v<Type> = true; \
    template<> \
    QDataStream &Serializer<Type>::serialize(QDataStream &stream, const Type &value); \
    template<> \
    QDataStream &Serializer<Type>::deserialize(QDataStream &stream, Type &obj);

namespace csrt::domain {
    struct MoveEdge;
    struct PositionStats;
    struct PositionNode;
    struct Header;
    struct RepertoireData;
} // namespace csrt::domain

namespace csrt::data {
    // Restricts the stream operators below to types with a Serializer specialisation.
    // Without it, argument-dependent lookup offers them for every type in csrt::data.
    template<typename T>
    inline constexpr bool is_qt_serializable_v = false;

    template<typename T>
    inline constexpr bool is_qt_serializable_v<QList<T>> = is_qt_serializable_v<T>;

    template<typename T>
    class Serializer
    {
    public:
        static QDataStream &serialize(QDataStream &stream, const T &value);

        static QDataStream &deserialize(QDataStream &stream, T &obj);
    };

    DECLARE_QT_SERIALIZABLE(domain::Header)

    DECLARE_QT_SERIALIZABLE(domain::PositionStats)

    DECLARE_QT_SERIALIZABLE(domain::MoveEdge)

    DECLARE_QT_SERIALIZABLE(domain::PositionNode)

    DECLARE_QT_SERIALIZABLE(domain::PositionGraph)

    DECLARE_QT_SERIALIZABLE(domain::RepertoireData)

    template<typename T>
        requires is_qt_serializable_v<T>
    QDataStream &operator<<(QDataStream &stream, const T &obj) {
        return Serializer<T>::serialize(stream, obj);
    }

    template<typename T>
        requires is_qt_serializable_v<T>
    QDataStream &operator>>(QDataStream &stream, T &obj) {
        return Serializer<T>::deserialize(stream, obj);
    }

    // template<typename T>
    // QDataStream &operator<<(QDataStream &stream, const QVector<T> &vector) {
    //     stream << static_cast<quint32>(vector.size());
    //     for (const auto &item: vector) {
    //         stream << item; // This will call your Serializer<T>::serialize
    //     }
    //     return stream;
    // }
    //
    // template<typename T>
    // QDataStream &operator>>(QDataStream &stream, QVector<T> &vector) {
    //     quint32 size;
    //     stream >> size;
    //     vector.clear();
    //     vector.reserve(size);
    //     for (quint32 i = 0; i < size; ++i) {
    //         T item;
    //         stream >> item; // This will call your Serializer<T>::deserialize
    //         vector.append(item);
    //     }
    //     return stream;
    // }
} // namespace csrt::data

#endif //CHESSREPO_QT_SERIALIZATION_H
