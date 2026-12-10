workspace "Opening Explorer" {
    model {
        csrt = softwareSystem "ChessStrategyReviewTool" {
            desktop = container "CSRT desktop app" "Shows chess positions and analysis." "C++ and Qt" {
                session = component "Session" "Tracks the board position." "Session state" "App"
                view = component "ExplorerViewModel" "Shows the published stats." "View model" "Presentation"
                table = component "ExplorerTableModel" "Provides rows for the move table." "Qt item model" "Presentation"
                explore = component "ExplorePosition" "Follows the position and passes on its results." "Use case" "App"
                results = component "ExplorerSession" "Stores every result and tracks pending requests." "Explorer results owner" "App"
                adapter = component "LichessExplorerService" "Implements OpeningExplorer by fetching from Lichess." "Data adapter" "Data"
            }
        }

        positionChanged = session -> explore "Announces position change" "" "Notification"
        askResults = explore -> results "explore(position)" "" "Wide label"
        queryAdapter = results -> adapter "explore(position)" "" "Port call"
        statsFound = adapter -> results "explored(position)" "" "Notification,Port notification"
        resultReady = results -> explore "resultReady(position)" "" "Notification,Wide label"
        currentStats = explore -> view "Publishes current result" "" "Notification"
        updateTable = view -> table "Updates move table"
    }

    views {
        dynamic desktop "OpeningExplorer" "A successful lookup for a board position not yet fetched." {
            title "Opening Explorer request flow"
            properties {
                "structurizr.title" "false"
                "structurizr.description" "false"
                "structurizr.metadata" "false"
            }

            positionChanged
            askResults
            queryAdapter
            statsFound
            resultReady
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
            relationship "Wide label" {
                width 260
                fontSize 20
            }
        }
    }
}
