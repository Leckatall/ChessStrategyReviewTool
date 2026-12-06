workspace "CSRT architecture overview" "The intended runtime structure and source-code dependencies of ChessStrategyReviewTool." {
    model {
        player = person "Chess player" "Studies openings and builds a repertoire."
        lichess = softwareSystem "Lichess" "Opening Explorer API" {
            tags "External"
        }
        files = softwareSystem "Local filesystem" "Saved repertoires and user settings." {
            tags "Local storage"
        }

        csrt = softwareSystem "ChessStrategyReviewTool" "A desktop tool for studying chess openings and maintaining repertoires." {
            desktop = container "CSRT desktop app" "Runs the chess study interface and application logic." "C++ and Qt" {
                interface = component "Desktop interface" "Board, opening statistics and repertoire editor." "Qt Widgets and presentation models" "Interface"
                adapters = component "Data adapters" "Handle network and file operations." "C++ and Qt" "Adapters"

                group "Application core" {
                    useCases = component "Use cases and session" "Run workflows and own the working state." "C++ and Qt Core" "Core"
                    domain = component "Chess domain" "Rules for positions, moves and repertoire lines." "C++" "Core"
                }
            }
        }

        player -> interface "Explores and edits lines" "" "Player interaction"
        interface -> useCases "Invokes use cases"
        useCases -> domain "Uses rules"
        useCases -> adapters "Uses app ports"
        adapters -> lichess "Fetch stats" "HTTPS" "External call"
        adapters -> files "Read and write" "" "External call"

        widgets = element "UI" "" "Qt widgets" "Layer node,Interface"
        presentation = element "Presentation" "" "View and item models" "Layer node,Interface,Presentation node"
        drivingPorts = element "Use cases" "" "Commands, reads and notifications" "Layer node,Core,Use case boundary"
        session = element "Session" "" "Owns working state" "Layer node,Core"
        drivenPorts = element "Driven ports" "" "Explorer, storage, settings" "Layer node,Core,Driven port boundary"
        data = element "Data adapters" "" "Network and file I/O" "Layer node,Adapters,Data node"
        chessRules = element "Domain" "" "Chess and repertoire rules" "Layer node,Core,Domain center"

        widgets -> presentation "" "" "Source dependency"
        presentation -> drivingPorts "" "" "Use-case access"
        drivingPorts -> session "" "" "Source dependency"
        drivingPorts -> chessRules "" "" "Source dependency"
        session -> chessRules "" "" "Source dependency"
        data -> drivenPorts "" "" "Source dependency"
    }

    views {
        component desktop "ArchitectureOverview" "The desktop application's components and their runtime collaborators." {
            include player interface useCases domain adapters lichess files
            title "CSRT desktop architecture"
            properties {
                "structurizr.title" "false"
                "structurizr.description" "false"
                "structurizr.metadata" "false"
            }
        }

        custom "ArchitectureLayers" {
            include widgets presentation drivingPorts session drivenPorts data chessRules
            title "CSRT ports and adapters"
            description "Source-code dependencies across the application boundary."
            properties {
                "structurizr.title" "false"
                "structurizr.description" "false"
                "structurizr.metadata" "false"
            }
        }

        styles {
            element "Element" {
                shape RoundedBox
                width 320
                height 170
                fontSize 24
                metadata false
                strokeWidth 2
            }
            element "Person" {
                shape Person
                width 220
                height 180
                description false
                background #eaf0f7
                stroke #7290ae
                color #17344e
            }
            element "Interface" {
                background #e7f0fc
                stroke #527db3
                color #143355
            }
            element "Core" {
                background #e5f4ef
                stroke #488472
                color #143e32
            }
            element "Adapters" {
                background #fbefdc
                stroke #a97941
                color #51341b
            }
            element "External" {
                background #f0f2f6
                stroke #7c8797
                color #253244
            }
            element "Local storage" {
                shape Cylinder
                height 188
                background #f0f2f6
                stroke #7c8797
                color #253244
            }
            element "Boundary" {
                color #41556d
                stroke #8496aa
                fontSize 25
            }
            element "Boundary:SoftwareSystem" {
                stroke #a9b5c3
                fontSize 20
                border Dashed
            }
            element "Group" {
                color #285e51
                stroke #589786
                fontSize 22
            }
            element "Layer node" {
                width 194
                height 134
                fontSize 22
            }
            element "Presentation node" {
                width 244
            }
            element "Driven port boundary" {
                width 227
                height 148
            }
            element "Data node" {
                width 214
            }
            element "Use case boundary" {
                width 200
                height 148
                stroke #2878a5
                strokeWidth 3
            }
            element "Domain center" {
                shape Ellipse
                width 300
                height 206
            }
            relationship "Relationship" {
                color #30475f
                style Solid
                fontSize 22
                width 128
                thickness 3
            }
            relationship "Player interaction" {
                position 72
            }
            relationship "External call" {
                position 36
                width 220
            }
            relationship "Source dependency" {
                thickness 2
            }
            relationship "Use-case access" {
                color #2878a5
                thickness 4
            }
        }
    }
}
