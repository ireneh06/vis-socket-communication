plugins {
  war
}

repositories {
  mavenCentral()
}

dependencies {
  // https://mvnrepository.com/artifact/jakarta.servlet/jakarta.servlet-api
    // Source: https://mvnrepository.com/artifact/org.apache.tomcat/tomcat-servlet-api
    implementation("org.apache.tomcat:tomcat-servlet-api:11.0.30")
}

val nameWar: String = "PrimitiveServlet"

tasks.war {
  destinationDirectory.set(file("./webapp"))
  archiveBaseName.set(nameWar)
  from("webapp/index.html")
  doLast {
    copy {
      println("*** copying war to root webapp folder ... ")
      val fromS: String = "${project.projectDir.absolutePath}\\webapp\\$nameWar.war"
      val intoS: String = "${rootProject.projectDir.absolutePath}\\webapps"
      from(fromS)
      into(intoS)
    }
  }
}

tasks.clean {
  val fN_a: String = "${project.projectDir.absolutePath}\\webapp\\$nameWar.war"
  val fN_b: String = "${rootProject.projectDir.absolutePath}\\webapps\\$nameWar.war"
  delete(files(fN_a))
  delete(files(fN_b))
}

tasks.withType<Tar> {
  duplicatesStrategy = DuplicatesStrategy.EXCLUDE
}
tasks.withType<Zip> {
  duplicatesStrategy = DuplicatesStrategy.EXCLUDE
}
