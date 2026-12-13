# AWS and DevOps Local Lab

A hands-on DevOps learning project running locally with WSL2 and Docker.

## Planned Architecture

- Two Docker application servers
- Nginx load balancer
- S3-compatible object storage
- DynamoDB local emulator
- Jenkins CI/CD pipeline
- Terraform infrastructure as code
- Prometheus monitoring
- Grafana dashboards
- Networking, DNS and SSL

## Environment

- Windows 11
- WSL2
- Ubuntu 22.04
- Docker Desktop
- Docker Compose

## Learning Goals

Build, deploy, monitor and automate a multi-container application
before deploying equivalent infrastructure on AWS.


Phase 1 - C++ application and Docker
![alt text](image.png)
What we built
- A C++ HTTP application using cpp-httplib.
- Three endpoints: /, /health, and /api/info.
- Configurable server name and port through environment variables.
- A multi-stage Dockerfile: build tools stay in the builder stage; the runtime image contains the application.
- Two application containers, each running the same image with a different server name.
What you learned
- HTTP APIs, ports, environment variables and health endpoints.
- Docker images versus containers.
- Dockerfile instructions and multi-stage builds.
- Container isolation, image layers and basic container lifecycle.


Phase 2 - Docker networking and Nginx
![alt text](image-1.png)
What we built
- A custom Docker bridge network: devops-network.
- Two application containers connected to that network.
- Docker embedded DNS, allowing containers to find each other by name.
- An Nginx reverse proxy exposed on host port 8080.
- An Nginx upstream group containing both application containers.
- Traffic forwarding using proxy_pass.
What you learned
- Forward proxy versus reverse proxy.
- Layer 4 versus Layer 7 load balancing.
- Docker DNS and dynamic container IPs.
- Round Robin load balancing.
- Stateless versus stateful applications.
- Horizontal versus vertical scaling.
- Basic troubleshooting using nslookup, curl, Docker logs and network inspection.
