workspace "Opening Explorer" {
    model {
        csrt = softwareSystem "ChessStrategyReviewTool" {
            desktop = container "CSRT desktop app" "Shows chess positions and analysis." "C++ and Qt" {
                session = component "Session" "Tracks the board position." "Session state" "App"
                view = component "ExplorerViewModel" "Requests stats for the current FEN." "View model" "Presentation"
                table = component "ExplorerTableModel" "Provides rows for the move table." "Qt item model" "Presentation"
                explore = component "ExplorePosition" "Filters replies by the current FEN." "Use case" "App"
                adapter = component "LichessExplorerService" "Implements OpeningExplorer for cached or remote stats." "Data adapter" "Data"
            }
        }

        positionChanged = session -> view "Announces position change" "" "Notification"
        requestStats = view -> explore "Requests stats for FEN"
        queryAdapter = explore -> adapter "explore(fen)" "" "Port call"
        statsFound = adapter -> explore "explored(position)" "" "Notification,Port notification"
        currentStats = explore -> view "Forwards matching result" "" "Notification"
        updateTable = view -> table "Updates move table"
    }

    views {
        dynamic desktop "OpeningExplorer" "A successful lookup for the current board position." {
            title "Opening Explorer request flow"
            properties {
                "structurizr.title" "false"
                "structurizr.description" "false"
                "structurizr.metadata" "false"
            }

            positionChanged
            requestStats
            queryAdapter
            statsFound
            currentStats
            updateTable
        }

        styles {
            element "Component" {
                shape RoundedBox
                width 342
                height 142
                fontSize 20
            }
            element "Presentation" {
                background #e7f0fc
                stroke #527db3
                color #143355
            }
            element "App" {
                background #e5f4ef
                stroke #488472
                color #143e32
            }
            element "Data" {
                background #fbefdc
                stroke #a97941
                color #51341b
            }
            relationship "Relationship" {
                color #294e6d
                style Solid
                fontSize 22
                width 182
                thickness 3
            }
            relationship "Notification" {
                color #596879
                style Dashed
            }
            relationship "Port call" {
                position 45
                fontSize 20
            }
            relationship "Port notification" {
                position 55
                width 238
                fontSize 20
            }
        }
    }
}
