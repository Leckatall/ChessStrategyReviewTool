workspace "Chessboard" {
    model {
        csrt = softwareSystem "ChessStrategyReviewTool" {
            desktop = container "CSRT desktop app" "Shows chess positions and analysis." "C++ and Qt" {
                component = component "BoardComponent" "UI · Hosts the board and its controls." "" "UI"
                view = component "BoardGraphicsView" "UI · Owns the scene, orientation and active drag." "" "UI"
                boardVM = component "BoardViewModel" "Presentation · Owns selection and target dots." "" "Presentation"
                play = component "PlayOnBoard" "App · Board commands, reads and signals." "" "App"
                session = component "Session" "App · Owns the shared position and arrows." "" "App"
                board = component "domain::Board" "Domain · Owns move history and legal targets." "" "Domain"
                explorer = component "ExplorerViewModel" "Presentation · Shows position statistics." "" "Presentation"
                explorePosition = component "ExplorePosition" "App · Explorer commands and lookups." "" "App"
                repertoire = component "RepertoireViewModel" "Presentation · Refreshes repertoire moves." "" "Presentation"
            }
        }

        component -> view "Hosts" "" "Ownership"
        view -> boardVM "Reads state" "" "Ownership"
        boardVM -> play "Uses" "" "Ownership"
        play -> session "Uses" "" "Ownership"
        session -> board "Holds" "" "Ownership"

        clicked = view -> boardVM "squareClicked(e4)" "" "Notification,Flow"
        tryMove = boardVM -> play "playMove(e2, e4)" "" "Flow"
        playUci = play -> session "playMove(e2e4)" "" "Flow"
        positionChanged = session -> play "positionChanged" "" "Notification,Flow,SharedPosition"
        relayPosition = play -> boardVM "positionChanged" "" "Notification,Flow,SharedPosition"
        rebuild = boardVM -> view "changed → rebuild" "" "Notification,Flow"

        drawn = view -> boardVM "arrowDrawn(e2, e4)" "" "Notification,Flow"
        draw = boardVM -> play "drawArrow" "" "Flow"
        add = play -> session "addArrow" "" "Flow"
        arrowsChanged = session -> play "arrowsChanged" "" "Notification,Flow"
        relayArrows = play -> boardVM "arrowsChanged" "" "Notification,Flow"

        explorer -> explorePosition "Play a listed move" "" "SharedPosition"
        explorePosition -> session "Play the move" "" "SharedPosition"
        repertoire -> session "Play a move" "" "SharedPosition"
        boardVM -> play "Undo" "" "SharedPosition"
        play -> session "Undo the last move" "" "SharedPosition"
        session -> explorePosition "positionChanged" "" "Notification,SharedPosition"
        session -> repertoire "positionChanged" "" "Notification,SharedPosition"

        viewport = element "Viewport pixels" "" "Mouse events arrive here." "Coordinates"
        scene = element "Scene coordinates" "" "64 square items store square IDs." "Coordinates"
        squares = element "Chess squares" "" "Selection, pieces and arrows use square IDs." "Coordinates"
        resize = element "Resize" "" "Scales the scene to fit the viewport." "UI"
        flip = element "Flip" "" "Switches the board's orientation." "UI"

        viewport -> scene "mapToScene()"
        scene -> squares "Read the hit square's ID"
        squares -> scene "squareOrigin() places items"
        scene -> viewport "Apply the view transform"
        resize -> viewport "Set the transform"
        flip -> scene "Reposition square items"
    }

    views {
        component desktop "BoardComponents" "The Chessboard components and their responsibilities." {
            include component view boardVM play session board
            exclude "relationship.tag!=Ownership"
        }

        dynamic desktop "BoardMove" "A click on e4 with e2 selected." {
            clicked
            tryMove
            playUci
            positionChanged
            relayPosition
            rebuild
        }

        component desktop "BoardSharedPosition" "How features change and observe the shared position." {
            include explorer explorePosition session repertoire play boardVM
            exclude "relationship.tag!=SharedPosition"
        }

        dynamic desktop "BoardArrows" "Adding an arrow between two squares." {
            drawn
            draw
            add
            arrowsChanged
            relayArrows
            rebuild
        }

        custom "BoardCoordinates" "Drawing and hit-testing use the same scene." {
            include viewport scene squares resize flip
        }

        properties {
            "structurizr.title" "false"
            "structurizr.description" "false"
            "structurizr.metadata" "false"
        }

        styles {
            element "Element" {
                shape RoundedBox
                width 324
                height 124
                fontSize 19
                metadata false
                strokeWidth 2
            }
            element "UI" {
                background #edf1f7
                stroke #667893
                color #26364b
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
            element "Domain" {
                background #fbefdc
                stroke #a97941
                color #51341b
            }
            element "Coordinates" {
                background #e7f0fc
                stroke #527db3
                color #143355
            }
            relationship "Relationship" {
                color #30475f
                fontSize 22
                thickness 3
                width 220
                style Solid
            }
            relationship "Notification" {
                color #596879
                style Dashed
            }
        }
    }
}
