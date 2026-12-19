plugins {
    // Apply the application plugin to add support for building a CLI application in Java.
    application
}

repositories {
    // Use Maven Central for resolving dependencies.
    mavenCentral()
}

dependencies {
    // https://mvnrepository.com/artifact/jakarta.xml.ws/jakarta.xml.ws-api
    // implementation("jakarta.xml.ws:jakarta.xml.ws-api:4.0.2")
}

application {
    // Define the main class for the application.
    // mainClass.set("at.fhooe.sail.mc.test.HelloWorldB")
}

val jarName = "EnvironmentI"

tasks.jar {
    archiveBaseName.set(jarName)
    doLast {
        copy {
            println("*** copying jar to general libs folder ... ")
            val bDir: String = layout.buildDirectory.get().toString()
            val fromS: String = "${bDir}\\libs\\${jarName}.jar"
            val intoS: String = "${rootProject.projectDir.absolutePath}\\libs"  // move to parent libs directory
            // println("from ${fromS}")
            // println("into ${intoS}")
            from(fromS)
            into(intoS)
        }
    }
}

tasks.clean {
    val fN: String = "${rootProject.projectDir.absolutePath}\\libs\\${jarName}.jar"
    // println("deleting ... ${fN}")
    delete(files(fN))
}
