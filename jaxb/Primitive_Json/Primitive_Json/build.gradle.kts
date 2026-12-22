plugins {
    // Apply the application plugin to add support for building a CLI application in Java.
    application
}

repositories {
    // Use Maven Central for resolving dependencies.
    mavenCentral()
}

dependencies {
    // Moxy-JAXB (XML & JSON)
    // https://mvnrepository.com/artifact/org.glassfish.jersey.media/jersey-media-moxy
    implementation("org.glassfish.jersey.media:jersey-media-moxy:4.0.3")
}

application {
    // Define the main class for the application.
    mainClass.set("at.fhooe.sail.vis.jaxb.Main")
}
