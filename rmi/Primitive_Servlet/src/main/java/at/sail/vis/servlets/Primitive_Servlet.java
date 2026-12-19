package at.sail.vis.servlets;

import jakarta.servlet.ServletException;
import jakarta.servlet.annotation.WebServlet;
import jakarta.servlet.http.HttpServlet;
import jakarta.servlet.http.HttpServletRequest;
import jakarta.servlet.http.HttpServletResponse;

import java.io.IOException;
import java.io.PrintWriter;

@WebServlet("/ping")
public class Primitive_Servlet extends HttpServlet {
    public void doGet(HttpServletRequest _req, HttpServletResponse _resp)
        throws ServletException, IOException {
        _resp.setContentType("text/html");
        _resp.setCharacterEncoding("UTF-8");

        // IEnvInterface cpp = new EnvironmentSocketJava();
        // IEnvInterface rmi = new EnvironmentRmiClient();
        // IEnvInterface rest = new EnvironmentRestClient();
        // Add dependencies
        PrintWriter out = _resp.getWriter();
        out.println("""
                <!DOCTYPE html>
                <html>
                <head>
                <tite>Hello world! </title>
                </head>
                </html>
                
                """);

        // Deploy in tomcat
        // http://localhost:8080/PrimitiveServlet/ping
    }
}