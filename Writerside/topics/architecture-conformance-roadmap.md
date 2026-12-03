# Architecture conformance roadmap

CSRT is moving towards the architecture described in [](layering-design.md). The roadmap identifies existing violations, restores the tests, and establishes working examples of both kinds of port before regular feature development begins. Qt usage in app and the mechanism for delivering change notifications through use cases remain open.

<timeline>
    <item title="1. Tag non-conforming code">
        <p>Review the code and build configuration against the accepted architecture conventions. Mark every violation with the existing <code>DEPRECATED</code> convention so contributors can recognise code that still needs to change.</p>
        <p><emphasis>Complete when</emphasis> the review has covered the codebase and every identified violation is tagged.</p>
    </item>
    <item title="2. Restore the test base">
        <p>Repair the existing test suite so it can serve as a baseline for the migration.</p>
        <p><emphasis>Complete when</emphasis> the test suite builds, runs and passes.</p>
    </item>
    <item title="3. Build and test the first driven port">
        <p>Establish the pattern for an app-layer operation that needs an external adapter. Use the opening explorer as the first example. The app requests opening statistics through a port it owns, and a data-layer adapter implements that port.</p>
        <p><emphasis>Complete when</emphasis> the app exercises the port and app-layer tests verify the behaviour with a fake explorer, without widgets or network access.</p>
    </item>
    <item title="4. Build the first use-case port for presentation">
        <p>Give a presenter a use-case port for one workflow, such as playing a move. Expose the commands, state reads and change notifications that the presenter needs for that workflow through use cases.</p>
        <p><emphasis>Complete when</emphasis> a presenter uses the port through a working desktop workflow.</p>
    </item>
    <item title="5. Migrate presentation and data to app-owned ports">
        <p>Migrate presentation's app commands, state reads and change subscriptions to use-case ports under <a href="0005-reach-the-app-layer-only-through-use-cases.md">ADR-0005</a>. Move direct session access from data behind app-owned driven ports. The session owns its state and announces changes from inside the app layer.</p>
        <p><emphasis>Complete when</emphasis> presentation accesses app exclusively through use cases, data adapters interact with app through driven ports, and all direct communication and build dependencies between presentation and data have been removed.</p>
    </item>
    <item title="6. Resolve the remaining tagged violations">
        <p>Fix or remove the remaining non-conforming code and build dependencies. Remove each architecture-related <code>DEPRECATED</code> tag once the underlying violation is resolved.</p>
        <p><emphasis>Complete when</emphasis> all tagged architecture violations are resolved, their tags are gone, and the test suite still passes.</p>
    </item>
    <item title="7. Begin regular feature development">
        <p>Use the working ports and their tests as examples when adding features to the codebase.</p>
    </item>
</timeline>
