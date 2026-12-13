#DevOps_Day02_131226.md

+++
title = "Learnings of the Day 13/12"
date = '2026-12-13'
draft = 'false'
tags = ["nginx", "apache", "reverse-proxy", "load-balancing", "osi-model", "docker", "docker-networking", "devops"]
categories = ["Days_Of_DevOps"]
+++

# Part 1: Nginx vs Apache Web Servers

## 1. Core Differences Between Nginx and Apache

Nginx and Apache are two popular open-source web servers used to serve web content, handle HTTP requests, and act as reverse proxies.

### Nginx vs Apache

| Feature | Nginx | Apache |
|---|---|---|
| Architecture | Asynchronous and event-driven, handling thousands of connections with relatively few worker processes. | Process- or thread-based architecture using Multi-Processing Modules (MPMs). |
| Static Content | Highly efficient at serving static assets such as images, CSS, and JavaScript. | Also supports static content, but can have higher per-connection overhead depending on configuration. |
| Dynamic Content | Passes requests to external processors such as PHP-FPM or application servers. | Can integrate language processors directly through modules or communicate with external processors. |
| Configuration | Centralized configuration files. | Supports centralized configuration and decentralized `.htaccess` files. |
| Memory Usage | Generally low and predictable under high concurrency. | Can consume more memory depending on its MPM and workload. |
| Modules | Supports built-in and dynamically loadable modules, although module availability and compatibility vary. | Has a large ecosystem of dynamically loadable modules. |

### Important Architectural Difference

**Nginx: Event-Driven Architecture**

Nginx uses an event-driven, asynchronous architecture.

Instead of creating a separate process or thread for every connection, a small number of worker processes can handle many simultaneous connections.

**Apache: Process/Thread-Based Architecture**

Apache supports different Multi-Processing Modules (MPMs):

- Prefork: Uses separate processes.
- Worker: Uses multiple processes with multiple threads.
- Event: Uses an event-driven approach to handle connections efficiently.

Therefore, Apache is not necessarily limited to one process per connection.

## 2. When to Choose Nginx

Nginx is particularly useful in the following scenarios:

1. **High concurrency and traffic:** Handles large numbers of simultaneous connections efficiently.
2. **Reverse proxy and load balancing:** Acts as a front-end traffic controller for Node.js, Python, Go, and Docker-based applications.
3. **Heavy static media:** Efficiently serves images, videos, CSS, JavaScript, and other static assets.
4. **Microservices architecture:** Provides a common entry point to multiple backend services.

## 3. When to Choose Apache

Apache is useful in scenarios such as:

1. **Shared hosting environments:** Individual website owners can configure settings through `.htaccess` without requiring root access.
2. **WordPress and legacy PHP applications:** Many existing CMS installations and plugins rely on `.htaccess` rules.
3. **Deep customization:** Offers a broad module ecosystem for authentication, security, and other server features.

### Quick Comparison

- Choose Nginx when you need high concurrency, reverse proxying, and efficient traffic distribution.
- Choose Apache when you need `.htaccess` flexibility or compatibility with existing Apache-based applications.

---

# Part 2: Proxy Servers & Reverse Proxy Architecture

## 4. What is a Proxy?

A **proxy is an intermediary server** that sits between a client (browser, mobile application, or `curl`) and another server.

Instead of the client communicating directly with the destination server, its traffic passes through the proxy first.

There are two major types:

### A. Forward Proxy (Client-Side Proxy)

A forward proxy sits in front of clients when they access external websites.

```text
       Client
          |
          v
    Forward Proxy
          |
          v
     Internet
          |
          v
    Destination
       Website
```

**How it works:**

1. The client sends a request to the forward proxy.
2. The proxy forwards the request to the destination website.
3. The website sees the proxy's IP address as the source of the request.
4. The response returns through the proxy.

**Use Cases:**

- Corporate internet filtering.
- Outbound access control.
- Content caching.
- Monitoring employee internet usage.
- Hiding client IP addresses from destination websites.

### B. Reverse Proxy (Server-Side Proxy)

A reverse proxy sits in front of backend application servers.

Clients connect to the reverse proxy, believing it is the destination server. The proxy forwards requests to the appropriate backend.

```text
           Clients
              |
              v
       Reverse Proxy
           Nginx
              |
       +------+------+
       |             |
       v             v
  App Server 1   App Server 2
    :8080          :8080
```

**Use Cases:**

- Load balancing.
- SSL/TLS termination.
- Caching.
- Security headers.
- Request routing.
- Hiding internal backend server details.

### Forward Proxy vs Reverse Proxy

| Feature | Forward Proxy | Reverse Proxy |
|---|---|---|
| Position | In front of clients | In front of backend servers |
| Represents | Client side | Server side |
| Main Purpose | Controls outbound traffic | Controls incoming traffic |
| Hides | Client IP from destination | Backend server details from clients |
| Example | Corporate proxy | Nginx reverse proxy |

## 5. Layer 4 vs Layer 7 Proxy and Load Balancing

A proxy or load balancer can operate at different OSI layers.

### Layer 4 (L4) Proxy / Load Balancer

Operates at the Transport Layer.

It forwards TCP/UDP connections or traffic based primarily on:

- Source IP address.
- Destination IP address.
- Source port.
- Destination port.
- Protocol.

It does not normally inspect HTTP URLs, cookies, or headers for routing decisions.

**Examples:**

- HAProxy in TCP mode.
- AWS Network Load Balancer (NLB).

### Layer 7 (L7) Reverse Proxy

Operates at the Application Layer.

It understands application-level protocols such as HTTP and HTTPS.

It can inspect:

- URLs and paths.
- HTTP headers.
- Cookies.
- Hostnames.
- Request methods.

Example:

```text
                  Client
                     |
                     v
                Nginx Proxy
                     |
             +-------+-------+
             |               |
             v               v
          /api/*          /static/*
             |               |
             v               v
       Backend Apps       Static Files
```

An L7 proxy can route:

- `/api` → Application servers.
- `/static` → Static content.
- `/admin` → Admin service.

### L4 vs L7 Comparison

| Feature | Layer 4 | Layer 7 |
|---|---|---|
| OSI Layer | Transport | Application |
| Understands | TCP/UDP connections | HTTP/HTTPS requests |
| Routing Based On | IP and ports | URLs, headers, cookies, hostnames |
| Protocol Awareness | Transport-level | Application-level |
| Example | AWS NLB | Nginx, HAProxy HTTP mode, AWS ALB |

**Remember:**

L4 decides where to forward traffic based on network connection information, while L7 can make decisions based on the actual application request.

---

# Part 3: OSI 7-Layer Networking Model

## 6. What is the OSI Model?

OSI stands for **Open Systems Interconnection**.

It is a conceptual networking model that divides communication into seven layers.

Each layer has a specific responsibility in transferring data between networked systems.

### OSI 7 Layers

| Layer | Name | Responsibility | Examples |
|---|---|---|---|
| 7 | Application | Provides network services to applications and APIs. | HTTP, HTTPS, DNS, SMTP, FTP, SSH, gRPC, WebSockets |
| 6 | Presentation | Handles data representation, formatting, encryption, and compression. | TLS/SSL, JSON, Protocol Buffers, XML, gzip, JPEG, UTF-8 |
| 5 | Session | Establishes, manages, and terminates logical communication sessions. | RPC sessions, database sessions, SMB sessions, TLS session resumption |
| 4 | Transport | Provides end-to-end communication between processes using ports. | TCP, UDP, port numbers, L4 load balancers |
| 3 | Network | Routes packets across networks using logical IP addresses. | IPv4, IPv6, ICMP, routers, VPC route tables |
| 2 | Data Link | Transfers frames across a local network and handles MAC addressing. | Ethernet, Wi-Fi, MAC addresses, switches, virtual Ethernet pairs |
| 1 | Physical | Transmits raw bits through physical media. | Ethernet cables, fiber optics, radio waves, physical NICs |

### Layer 7: Application Layer

**What it does:**

Provides network services directly to user applications and APIs.

**Examples:**

- HTTP/HTTPS.
- DNS.
- SMTP.
- FTP.
- SSH.
- gRPC.
- WebSockets.

In our DevOps lab:

- C++ `cpp-httplib` endpoints.
- Nginx HTTP reverse-proxy routing.
- `/api` and `/health` endpoints.

### Layer 6: Presentation Layer

**What it does:**

Handles data formatting, serialization, compression, and encryption/decryption so both communicating systems can interpret data correctly.

**Examples:**

- TLS/SSL encryption (HTTPS).
- JSON.
- Protocol Buffers (`.proto`).
- XML.
- gzip compression.
- JPEG.
- UTF-8 encoding.

### Layer 5: Session Layer

**What it does:**

Establishes, manages, and terminates communication sessions or logical dialogs between endpoints.

**Examples:**

- RPC/gRPC streams.
- Database connection sessions.
- SMB sessions.
- TLS session resumption.
- HTTP keep-alive (a related persistent-connection concept).

### Layer 4: Transport Layer

**What it does:**

Provides end-to-end communication between processes using port numbers, reliability, flow control, or low-latency datagrams.

**Examples:**

**TCP (Transmission Control Protocol)**

- Connection-oriented.
- Reliable and ordered byte stream.
- Used by HTTP and our C++ application on port `8080`.

**UDP (User Datagram Protocol)**

- Connectionless.
- Low-overhead datagram communication.
- Used by DNS and real-time voice/video applications.

**Port numbers:**

- HTTP: 80.
- HTTPS: 443.
- C++ application: 8080.

### Layer 3: Network Layer

**What it does:**

Routes packets across different networks and subnets using logical IP addresses.

**Examples:**

- IPv4.
- IPv6.
- ICMP (ping).
- Routers.
- VPC route tables.
- Docker bridge subnets (e.g., `172.20.x.x`).

### Layer 2: Data Link Layer

**What it does:**

Transfers frames across a single local network link between directly connected nodes.

It handles MAC addressing and error detection.

**Examples:**

- Ethernet (802.3).
- Wi-Fi (802.11).
- MAC addresses.
- Network switches.
- Virtual Ethernet (veth) pairs.
- Docker `docker0` and bridge networking.

### Layer 1: Physical Layer

**What it does:**

Transmits raw bits (0s and 1s) as electrical, optical, or radio signals.

**Examples:**

- Cat6/Cat7 copper Ethernet cables.
- Fiber-optic cables.
- Wi-Fi radio waves.
- USB/PCIe links.
- Physical Network Interface Cards (NICs).
- Hubs and repeaters.

### Easy Way to Remember the OSI Layers

```text
+---------------------------+
| 7. Application            |
| HTTP, HTTPS, DNS, SSH     |
+---------------------------+
| 6. Presentation           |
| TLS, JSON, gzip           |
+---------------------------+
| 5. Session                |
| Sessions, RPC              |
+---------------------------+
| 4. Transport              |
| TCP, UDP, Ports           |
+---------------------------+
| 3. Network                |
| IP, ICMP, Routing         |
+---------------------------+
| 2. Data Link              |
| Ethernet, MAC, Switches   |
+---------------------------+
| 1. Physical               |
| Cables, Fiber, Radio      |
+---------------------------+
```

**Note:** The OSI model is a conceptual reference. Modern TCP/IP networking does not always map protocols into separate OSI layers perfectly. For example, TLS is commonly associated with the presentation layer conceptually, but in real implementations it operates between application protocols and the transport layer.

## 7. Quick Troubleshooting Mental Model Across OSI Layers

Understanding the OSI layers helps identify where a networking problem might originate.

| Problem | Layer to Investigate | What to Check |
|---|---|---|
| Ping fails or wrong IP | Layer 3 | IP addressing, routing, subnets |
| Connection refused | Layer 4 | Is the application listening on the expected port? |
| Connection timeout | Layers 3–4 | Routing, firewall, security groups, port accessibility |
| 502 Bad Gateway | Layer 7 | Nginx upstream availability, hostname, and port |
| 404 on `/api` | Layer 7 | Nginx location rules and backend endpoint |
| DNS resolution failure | Application/Network stack | DNS server, container DNS, hostname configuration |

### Practical Example

Suppose your C++ application runs inside a Docker container on port `8080`.

```text
Browser
   |
   v
localhost:8080
   |
   v
Nginx Load Balancer
   |
   v
app-server-1:8080
```

If you encounter:

- Wrong IP: Investigate Layer 3.
- Connection refused: Check whether the application listens on `0.0.0.0:8080`.
- 502 Bad Gateway: Check Nginx upstream configuration and backend connectivity.
- 404 Not Found: Check the URL path and application routing.

---

# Part 4: Hosting Types & Infrastructure

## 8. Different Types of Hosting

Hosting is the process of providing computing resources to run websites, applications, APIs, and services.

There are several hosting models.

### A. Shared Hosting

Multiple customers share the same physical server and its resources.

**Characteristics:**

- Low cost.
- Limited server-level control.
- Provider manages most infrastructure.
- Suitable for small websites and blogs.

**Example:** Traditional WordPress hosting.

### B. VPS (Virtual Private Server)

A physical server is divided into multiple virtual servers using virtualization technology.

Each VPS has its own allocated resources and operating system environment.

**Characteristics:**

- More control than shared hosting.
- Dedicated virtual CPU/RAM allocations.
- Root or administrator access.
- Suitable for small and medium applications.

**Example:** Running Ubuntu with Nginx and Docker on a VPS.

### C. Dedicated Server

An entire physical server is allocated to one customer.

**Characteristics:**

- Full hardware resources.
- High customization.
- More control over infrastructure.
- Higher cost and maintenance responsibility.

**Example:** Running a high-traffic application on dedicated hardware.

### D. Cloud Hosting

Applications run on cloud infrastructure using services provided by cloud providers.

**Characteristics:**

- On-demand resources.
- Flexible scaling.
- Pay-as-you-go pricing.
- Managed databases, networking, storage, and compute services.

**Examples:**

- AWS.
- Microsoft Azure.
- Google Cloud.
- Oracle Cloud Infrastructure (OCI).

### E. Container-Based Hosting

Applications are packaged into containers and deployed using container runtimes or orchestration platforms.

**Characteristics:**

- Portable application environments.
- Consistent deployment.
- Resource isolation.
- Easy horizontal scaling.
- Supports microservices architectures.

**Examples:**

- Docker.
- Kubernetes.
- Amazon ECS.
- Amazon EKS.

### Hosting Comparison

| Hosting Type | Resource Sharing | Control | Cost |
|---|---|---|---|
| Shared Hosting | Shared | Low | Low |
| VPS | Virtualized resources | Medium/High | Medium |
| Dedicated | Entire physical server | High | High |
| Cloud | On-demand cloud resources | High | Variable |
| Containers | Depends on underlying infrastructure | Application-level control | Depends on infrastructure |

---

# Part 5: Docker Networking & Container DNS

## 9. Why Use Container Names Instead of Hardcoded IP Addresses?

In Docker, container IP addresses are dynamically assigned.

For example:

```text
app-server-1 → 172.20.0.2
app-server-2 → 172.20.0.3
nginx-lb     → 172.20.0.4
```

These IP addresses can change when containers are removed and recreated.

Therefore, hardcoding container IP addresses inside `nginx.conf` is not a reliable approach.

Instead, use container names:

```nginx
upstream app_backend {
    server app-server-1:8080;
    server app-server-2:8080;
}
```

Docker's built-in DNS resolves these names to their current container IP addresses on a user-defined bridge network.

**Important:** Nginx must be able to refresh DNS resolution when container IPs change. Depending on the Nginx configuration and version, a static upstream hostname can be resolved when Nginx loads its configuration. For dynamic updates, configure DNS resolution appropriately or reload Nginx after backend recreation.

## 10. Why Create a Custom User-Defined Bridge Network?

Instead of using Docker's default `bridge` network, we created:

```bash
docker network create devops-network
```

A user-defined bridge network provides several benefits.

### 1. Automatic DNS Resolution

Containers can communicate with each other using container names.

Example:

```text
app-server-1
app-server-2
nginx-lb
```

The default Docker `bridge` network does not provide the same automatic container-name resolution.

### 2. Network Isolation

Only containers connected to the same network can communicate through that network.

This prevents unrelated containers from automatically accessing the lab services.

### 3. Dynamic IP Assignment

Container IP addresses can change when containers are recreated.

Using container names avoids the need to manually update IP addresses in Nginx configuration.

### 4. Easy Service Communication

Nginx can communicate directly with the application containers using their internal ports.

Example:

```text
             devops-network
       +-----------------------+
       |                       |
       |       nginx-lb        |
       |           |           |
       |     +-----+-----+     |
       |     |           |     |
       |     v           v     |
       | app-server-1  app-server-2
       |    :8080         :8080 |
       |                       |
       +-----------------------+
```

## 11. What is BusyBox? Understanding `busybox:1.36`

BusyBox is an ultra-lightweight Linux utility package often called the **Swiss Army Knife of Embedded Linux**.

It combines many common Unix utilities into a single small executable.

Examples include:

- `ls`
- `cp`
- `mv`
- `sh`
- `grep`
- `awk`
- `cat`
- `nslookup`

### Breaking Down `busybox:1.36`

```text
busybox:1.36
    |       |
    |       +---- Version Tag
    |
    +------------ Image Name
```

**`busybox`**

Specifies the official BusyBox Docker image available on Docker Hub.

**`:1.36`**

Specifies the image tag corresponding to BusyBox version 1.36 instead of using the potentially changing `latest` tag.

**Why use BusyBox?**

- Very small image.
- Fast downloads.
- Useful networking utilities.
- Excellent for temporary debugging containers.
- Useful for lightweight scripts and init containers.

### Common Use Cases

**1. Debugging and Testing**

```bash
docker run -it --rm busybox:1.36 sh
```

Starts a temporary interactive shell.

**2. Network Troubleshooting**

```bash
docker run --rm \
  --network devops-network \
  busybox:1.36 \
  nslookup app-server-2
```

**3. Lightweight Container Environments**

BusyBox can be used as a base image for applications that need only a minimal runtime environment, provided their binary and required libraries are compatible.

### Important Limitations

- No built-in package manager like `apt` or `apk`.
- Commands are stripped-down versions of standard Linux utilities.
- Some advanced GNU command options may not be available.
- Not a complete replacement for Ubuntu or Debian.

## 12. Understanding the `docker run` BusyBox Networking Command

Command:

```bash
docker run --rm \
  --network devops-network \
  busybox:1.36 \
  nslookup app-server-2
```

### Step-by-Step Breakdown

| Argument | Meaning |
|---|---|
| `docker run` | Creates and starts a new container. |
| `--rm` | Automatically removes the container after the command finishes. |
| `--network devops-network` | Connects the temporary container to the custom Docker network. |
| `busybox:1.36` | Specifies the lightweight debugging image. |
| `nslookup app-server-2` | Queries DNS to resolve the container name. |
| `\` | Shell line-continuation character. |

### What Happens Internally?

1. Docker creates a temporary BusyBox container.
2. It attaches the container to `devops-network`.
3. BusyBox executes `nslookup`.
4. Docker's internal DNS resolves `app-server-2` to its container IP.
5. The command prints the DNS result.
6. `--rm` automatically removes the temporary container.

### Why Is This Pattern Useful?

Production containers are often intentionally minimal.

They may not include tools such as:

- `nslookup`
- `ping`
- `curl`
- `netstat`

Instead of installing debugging tools inside the application container, we can launch a temporary BusyBox container on the same network.

This is a clean and non-invasive debugging technique.

## 13. What is `nslookup`?

`nslookup` stands for **Name Server Lookup**.

It is a command-line utility used to query DNS servers and retrieve domain-to-IP mappings.

Example:

```bash
nslookup app-server-2
```

Possible output:

```text
Server:    127.0.0.11
Address:   127.0.0.11:53

Name:      app-server-2
Address:   172.20.0.3
```

Here:

- `127.0.0.11` is Docker's embedded DNS resolver inside the container.
- `app-server-2` is the container hostname being queried.
- `172.20.0.3` is the resolved container IP in this example.

**Remember:** DNS allows us to use names instead of remembering dynamically assigned IP addresses.

---

# Part 6: Docker + Nginx Reverse Proxy Architecture

## 14. Why Remove `-p 8081:8080` and `-p 8082:8080` from Application Containers?

In Phase 1, we ran application containers with host port mappings:

```bash
docker run -d \
  --name app-server-1 \
  -p 8081:8080 \
  devops-cpp-app:1.0
```

```bash
docker run -d \
  --name app-server-2 \
  -p 8082:8080 \
  devops-cpp-app:1.0
```

This exposed both application containers directly to the Docker host.

In Phase 2, we introduced Nginx as a reverse proxy and load balancer.

Now Nginx acts as the single entry point.

```text
                Client
                   |
                   v
              localhost:8080
                   |
                   v
                nginx-lb
                   |
          +--------+--------+
          |                 |
          v                 v
     app-server-1      app-server-2
        :8080              :8080
```

We no longer need to publish application container ports to the host.

The application containers can run with:

```bash
docker run -d \
  --name app-server-1 \
  --network devops-network \
  -e APP_SERVER_NAME=app-server-1 \
  devops-cpp-app:1.0
```

```bash
docker run -d \
  --name app-server-2 \
  --network devops-network \
  -e APP_SERVER_NAME=app-server-2 \
  devops-cpp-app:1.0
```

Nginx is published to the host:

```bash
-p 8080:80
```

### Why Is This Better?

1. Nginx becomes the single public entry point.
2. Application containers are not directly exposed through host ports.
3. Backend traffic stays inside the Docker network.
4. Security and routing are centralized.
5. Clients do not need to know which backend server handles their requests.

**Important:** Removing port publishing prevents direct host-port exposure, but it does not mean the containers are completely inaccessible from the host or other privileged Docker-connected environments.

## 15. Why Does Nginx Use `app-server-1:8080` Instead of `localhost:8081`?

This is one of the most important Docker networking concepts.

Inside a container:

```text
localhost = 127.0.0.1
```

It always refers to the same container's own network namespace.

Therefore, inside `nginx-lb`:

- `localhost` refers to Nginx itself.
- `app-server-1` refers to the first application container.
- `app-server-2` refers to the second application container.

Since all containers are connected to `devops-network`, Docker DNS resolves the application container names.

Correct Nginx configuration:

```nginx
upstream app_backend {
    server app-server-1:8080;
    server app-server-2:8080;
}
```

Incorrect approach:

```nginx
upstream app_backend {
    server localhost:8081;
    server localhost:8082;
}
```

The latter would attempt to reach ports on the Nginx container itself.

### Remember

- Host port: Used to access published container services from outside the container network.
- Container port: Used for communication with the application inside its container.
- Container name: Used to identify another container through Docker DNS.

---

# Part 7: Nginx Configuration & Load Balancing

## 16. What Do `upstream`, `proxy_pass`, and `proxy_set_header` Do?

These are important directives inside `nginx.conf`.

### A. `upstream`

The `upstream` directive defines a group of backend application servers.

Example:

```nginx
upstream app_backend {
    server app-server-1:8080;
    server app-server-2:8080;
}
```

Here:

- `app_backend` is the upstream group name.
- `app-server-1:8080` is the first backend.
- `app-server-2:8080` is the second backend.

By default, Nginx distributes requests using Round Robin.

### B. `proxy_pass`

The `proxy_pass` directive forwards client requests to the specified backend or upstream group.

Example:

```nginx
location / {
    proxy_pass http://app_backend;
}
```

When a client sends a request to Nginx, it forwards the request to one of the servers in `app_backend`.

### C. `proxy_set_header`

When Nginx forwards a request, the backend may otherwise see Nginx's connection as the immediate source.

The `proxy_set_header` directives preserve important original request metadata.

Example:

```nginx
location / {
    proxy_pass http://app_backend;

    proxy_set_header Host $host;
    proxy_set_header X-Real-IP $remote_addr;
    proxy_set_header X-Forwarded-For $proxy_add_x_forwarded_for;
    proxy_set_header X-Forwarded-Proto $scheme;
}
```

| Header | Purpose |
|---|---|
| `Host` | Preserves the original requested hostname. |
| `X-Real-IP` | Passes the client's IP address to the backend. |
| `X-Forwarded-For` | Maintains the forwarded client IP chain. |
| `X-Forwarded-Proto` | Indicates whether the original client request used HTTP or HTTPS. |

### Complete Nginx Configuration Example

```nginx
events {}

http {
    upstream app_backend {
        server app-server-1:8080;
        server app-server-2:8080;
    }

    server {
        listen 80;

        location / {
            proxy_pass http://app_backend;

            proxy_set_header Host $host;
            proxy_set_header X-Real-IP $remote_addr;
            proxy_set_header X-Forwarded-For $proxy_add_x_forwarded_for;
            proxy_set_header X-Forwarded-Proto $scheme;
        }
    }
}
```

## 17. What Does `-v "$PWD/nginx.conf:/etc/nginx/nginx.conf:ro"` Do?

Command:

```bash
docker run -d \
  --name nginx-lb \
  --network devops-network \
  -p 8080:80 \
  -v "$PWD/nginx.conf:/etc/nginx/nginx.conf:ro" \
  nginx:latest
```

This uses a Docker bind mount.

### Breakdown

| Component | Meaning |
|---|---|
| `-v` | Creates a mount between the host and container. |
| `$PWD` | Current working directory on the host. |
| `nginx.conf` | Configuration file on the host. |
| `/etc/nginx/nginx.conf` | Destination path inside the container. |
| `:ro` | Mounts the file as read-only. |

### Why Use a Bind Mount?

1. Keeps configuration files on the host.
2. Allows editing Nginx configuration without rebuilding an image.
3. Makes configuration reusable.
4. Read-only mounting prevents the container from modifying the mounted configuration file.

**Important:** Updating the host configuration file does not automatically reload Nginx. You must reload or restart Nginx to apply the changes.

---

# Part 8: Load Balancing Concepts

## 18. Why Do We Need a Load Balancer?

Imagine your application receives 10,000 requests.

If only one application server handles all requests:

- CPU usage may increase significantly.
- Memory consumption may increase.
- Response times may become slower.
- The application may become unavailable under heavy traffic.

Instead, we can run multiple application server instances and distribute incoming requests.

### Without Load Balancing

```text
          10,000 Requests
                 |
                 v
           App Server 1
                 |
                 v
           Overloaded
```

### With Load Balancing

```text
             Clients
                |
                v
          Nginx Load Balancer
                |
         +------+------+
         |             |
         v             v
    App Server 1  App Server 2
         |             |
         +------+------+
                |
                v
          Shared Workload
```

### Benefits

1. Distributes traffic across multiple application instances.
2. Prevents a single backend from handling all requests.
3. Supports horizontal scaling.
4. Provides a single entry point for clients.
5. Allows backend servers to be added or removed without changing the client URL.
6. Can improve availability when properly configured with failure handling and health monitoring.

### Horizontal vs Vertical Scaling

**Vertical Scaling:**

Increase the resources of an existing server.

Example:

```text
2 CPU / 4 GB RAM
       |
       v
8 CPU / 16 GB RAM
```

**Horizontal Scaling:**

Add more application server instances.

```text
       App Server 1
            |
            v
       App Server 2
            |
            v
       App Server 3
```

Nginx can distribute incoming requests across these instances.

## 19. Different Nginx Load-Balancing Methods

Nginx open-source supports multiple upstream load-balancing methods.

### Load-Balancing Comparison

| Method | Directive | How It Works | Best Use Case |
|---|---|---|---|
| Round Robin | Default | Distributes requests sequentially across servers. | Similar servers with uniform workloads. |
| Weighted | `weight=N` | Gives higher-weighted servers proportionally more requests. | Servers with different CPU/RAM capacities. |
| Least Connections | `least_conn;` | Selects the server with the fewest active connections, considering weights. | Requests with different processing times. |
| IP Hash | `ip_hash;` | Uses the client's IP address to select a backend consistently. | Basic session persistence. |
| Generic Hash | `hash $key;` | Uses a custom key to select a backend. | Consistent routing and cache affinity. |
| Random | `random;` | Selects a server randomly. | Distributed traffic environments. |

**Important:** Weighted routing is a server parameter, not a separate load-balancing algorithm. It can be combined with supported methods.

### A. Round Robin (Default)

Round Robin distributes requests sequentially.

Example:

```nginx
upstream app_backend {
    server app-server-1:8080;
    server app-server-2:8080;
}
```

Request distribution:

```text
Request 1 → app-server-1
Request 2 → app-server-2
Request 3 → app-server-1
Request 4 → app-server-2
```

No additional directive is required.

### B. Weighted Load Balancing

Weighted load balancing sends proportionally more requests to servers with higher weights.

Example:

```nginx
upstream app_backend {
    server app-server-1:8080 weight=3;
    server app-server-2:8080 weight=1;
}
```

Expected distribution over many requests:

```text
app-server-1 → Approximately 75%
app-server-2 → Approximately 25%
```

Useful when one backend has more CPU, RAM, or processing capacity than another.

### C. Least Connections

The `least_conn` directive selects the backend with the fewest active connections, taking server weights into account.

Example:

```nginx
upstream app_backend {
    least_conn;

    server app-server-1:8080;
    server app-server-2:8080;
}
```

Useful when requests take different amounts of time to complete.

For example, one request may finish in 100 ms while another takes 10 seconds.

Least Connections can help prevent one server from accumulating too many long-running requests.

### D. IP Hash

The `ip_hash` directive uses the client's IP address to select a backend.

Example:

```nginx
upstream app_backend {
    ip_hash;

    server app-server-1:8080;
    server app-server-2:8080;
}
```

A returning client will generally be directed to the same backend while the server membership remains unchanged.

**Use Case:**

Basic session persistence when application sessions are stored locally on a backend.

**Limitation:**

If multiple clients share the same public IP (for example, behind a corporate NAT), they may be directed to the same backend.

IP Hash is not a replacement for shared session storage.

### E. Generic Hash

Generic Hash allows you to choose a custom variable as the routing key.

Example:

```nginx
upstream app_backend {
    hash $request_uri consistent;

    server app-server-1:8080;
    server app-server-2:8080;
}
```

Here:

- `$request_uri` is the routing key.
- Requests with the same URI generally map to the same backend.
- `consistent` minimizes remapping when servers are added or removed.

**Use Case:**

Improving cache locality by directing identical URLs to the same backend.

You can also use other variables, such as a suitable cookie or request parameter, depending on the application.

### F. Random Load Balancing

The `random` directive selects a backend randomly.

Example:

```nginx
upstream app_backend {
    random;

    server app-server-1:8080;
    server app-server-2:8080;
}
```

You can also combine random selection with Least Connections:

```nginx
upstream app_backend {
    random two least_conn;

    server app-server-1:8080;
    server app-server-2:8080;
}
```

This selects two servers randomly and sends the request to the one with fewer active connections.

### Quick Revision

```text
Round Robin       → Sequential distribution
Weighted          → Based on server capacity
Least Connections → Fewest active connections
IP Hash           → Based on client IP
Generic Hash      → Based on custom key
Random            → Random server selection
```

**Important:** These are request distribution strategies, not guarantees of application availability. Open-source Nginx primarily uses passive upstream failure handling; active health checks are available through additional modules or commercial Nginx features.

---

# Part 9: Stateless vs Stateful Applications

## 20. What is the Difference Between Stateless and Stateful Applications?

This is important when running multiple application containers behind a load balancer.

### Stateless Application

A stateless application does not maintain per-user session state in its own local memory or local disk between requests.

Each request carries the information needed to process it, or the required state is stored in an external service.

Example:

```text
          Nginx
            |
      +-----+-----+
      |           |
      v           v
   Server 1    Server 2
      |           |
      +-----+-----+
            |
       Any server
       can process
       the request
```

**Characteristics:**

- Any healthy replica can process a request.
- Easy to scale horizontally.
- No dependency on a particular application instance for local session state.
- Works well with Round Robin and Least Connections.

### Stateful Application

A stateful application maintains ongoing context or session data associated with a particular server instance or persistent storage.

Examples:

- In-memory user sessions stored on one server.
- User uploads stored only on one container's filesystem.
- Application state stored in local memory.

**Characteristics:**

- Requests may depend on previous requests.
- A particular server may need to handle subsequent requests.
- Scaling can be more complicated.
- Losing an instance can result in lost local state.

### How to Identify Whether an Application Is Stateless or Stateful?

Ask these questions:

1. Does the application store user sessions in local memory?
2. Does it save uploaded files only inside the container?
3. Does it depend on data available only on one server?
4. Can another application instance process the same user's next request?

If another instance can process the next request without losing required context, the application is generally stateless from the application-server perspective.

### How to Make Stateful Applications Easier to Scale?

Move shared state into external services.

Examples:

| State | Recommended Storage |
|---|---|
| User sessions | Redis or shared session database |
| Application records | PostgreSQL or MySQL |
| Uploaded files | Object storage or shared storage |
| Cache | Redis or Memcached |

This allows multiple application replicas to access the same state.

---

# Part 10: Capacity Planning & Monitoring

## 21. What is Capacity Planning?

Capacity Planning means estimating how much infrastructure your application needs to handle current and future workloads.

It includes estimating:

- CPU requirements.
- RAM requirements.
- Disk storage.
- Network bandwidth.
- Number of application instances.
- Expected request volume.

### Example

Imagine our lab has:

```text
WSL2 Environment:
CPU  : 12 CPUs
RAM  : Approximately 7.4 GiB

Application:
app-server-1
app-server-2

Reverse Proxy:
nginx-lb
```

Choosing `-j2` during C++ compilation and running two application containers behind Nginx is a small-scale example of capacity planning.

For a production system, we would also measure real resource consumption, request rates, and response latency before deciding capacity.

## 22. What is Monitoring?

Monitoring means continuously collecting and observing information about running applications and infrastructure.

The goal is to understand whether the system is healthy, slow, overloaded, or failing.

### What Should We Monitor?

**1. Infrastructure Metrics**

- CPU usage.
- Memory usage.
- Disk usage.
- Network bandwidth.

**2. Application Metrics**

- Request rate.
- Response latency.
- Error rate.
- HTTP 4xx responses.
- HTTP 5xx responses.

**3. Logs**

- Nginx access logs.
- Nginx error logs.
- C++ application logs.
- Docker container logs.

### Monitoring Tools

| Tool | Purpose |
|---|---|
| Prometheus | Collects and stores metrics. |
| Grafana | Visualizes metrics using dashboards. |
| Node Exporter | Exposes Linux system metrics. |
| cAdvisor | Collects container resource metrics. |
| Loki | Aggregates and stores logs. |

**Remember:**

Capacity Planning helps determine how much infrastructure is required, while Monitoring tells us how the existing infrastructure is performing.

---

# Part 11: Nginx Troubleshooting & Practical Commands

## 23. What Does `docker exec nginx-lb nginx -t` Mean?

Command:

```bash
docker exec nginx-lb nginx -t
```

In this command, `-t` is an **Nginx flag, not a Docker flag**.

It tests the Nginx configuration for syntax errors.

### Command Breakdown

| Component | Meaning |
|---|---|
| `docker exec` | Executes a command inside an existing running container. |
| `nginx-lb` | Name of the running Nginx container. |
| `nginx` | Nginx executable inside the container. |
| `-t` | Tests the Nginx configuration. |

### What Does Nginx Check?

- Syntax errors.
- Invalid directives.
- Missing configuration files.
- Invalid configuration structure.
- Problems in included configuration files.

Example output:

```text
nginx: the configuration file /etc/nginx/nginx.conf syntax is ok
nginx: configuration file /etc/nginx/nginx.conf test is successful
```

### Why Is This Useful?

Before reloading Nginx, we should validate the configuration.

If the syntax is incorrect, Nginx will report the error instead of applying the invalid configuration.

### Test and Reload Nginx

```bash
docker exec nginx-lb nginx -t
```

If successful:

```bash
docker exec nginx-lb nginx -s reload
```

The reload command applies the updated configuration without requiring a full container restart.

## 24. Troubleshooting Exercises

| Problem | Command | Purpose |
|---|---|---|
| Container not running | `docker ps -a` | Check container status. |
| Nginx errors | `docker logs nginx-lb` | Inspect Nginx logs. |
| Application errors | `docker logs app-server-1` | Inspect application logs. |
| Nginx syntax error | `docker exec nginx-lb nginx -t` | Validate Nginx configuration. |
| Network details | `docker network inspect devops-network` | Inspect Docker network configuration. |
| DNS resolution | `docker run --rm --network devops-network busybox:1.36 nslookup app-server-2` | Check container DNS resolution. |
| Restart Nginx | `docker restart nginx-lb` | Restart the Nginx container. |
| Reload Nginx | `docker exec nginx-lb nginx -s reload` | Apply updated Nginx configuration. |
| Inspect container | `docker inspect nginx-lb` | Inspect container details. |
| Check running containers | `docker ps` | List active containers. |

### Recommended Troubleshooting Sequence

When the application is not accessible:

**Step 1: Check containers**

```bash
docker ps -a
```

**Step 2: Check application logs**

```bash
docker logs app-server-1
docker logs app-server-2
```

**Step 3: Check Nginx logs**

```bash
docker logs nginx-lb
```

**Step 4: Validate Nginx configuration**

```bash
docker exec nginx-lb nginx -t
```

**Step 5: Inspect Docker networking**

```bash
docker network inspect devops-network
```

**Step 6: Test DNS resolution**

```bash
docker run --rm \
  --network devops-network \
  busybox:1.36 \
  nslookup app-server-1
```

**Step 7: Test application connectivity**

If the application exposes an HTTP health endpoint:

```bash
docker run --rm \
  --network devops-network \
  busybox:1.36 \
  wget -qO- http://app-server-1:8080/health
```

**Step 8: Test through Nginx**

```bash
curl http://localhost:8080/health
```

This sequence helps isolate whether the problem is related to the application, Docker DNS, networking, or Nginx routing.

---

# Part 12: Key Takeaways

Today's learning covered the following major DevOps concepts:

### 1. Web Servers
- Nginx vs Apache.
- Event-driven vs process/thread-based architectures.
- When to choose Nginx or Apache.

### 2. Proxy Architecture
- Forward proxy vs reverse proxy.
- Layer 4 vs Layer 7 load balancing.
- Reverse proxy use cases.

### 3. Networking Fundamentals
- OSI 7-layer model.
- TCP vs UDP.
- IP addresses, ports, MAC addresses, and DNS.
- Troubleshooting using OSI layers.

### 4. Hosting Infrastructure
- Shared hosting.
- VPS.
- Dedicated servers.
- Cloud hosting.
- Container-based hosting.

### 5. Docker Networking
- Custom bridge networks.
- Docker embedded DNS.
- Dynamic container IP addresses.
- Container-name-based communication.
- BusyBox for temporary network debugging.
- `nslookup` for DNS troubleshooting.

### 6. Nginx & Load Balancing
- `upstream`.
- `proxy_pass`.
- `proxy_set_header`.
- Reverse proxy architecture.
- Round Robin, Weighted, Least Connections, IP Hash, Generic Hash, and Random.

### 7. Application Architecture
- Stateless vs Stateful applications.
- Horizontal vs Vertical scaling.
- Capacity Planning.
- Monitoring.

### 8. Troubleshooting
- Nginx configuration validation.
- Docker logs.
- Docker network inspection.
- DNS resolution testing.
- Backend connectivity testing.

---

# Next Learning Focus

1. Configure and experiment with different Nginx load-balancing algorithms.
2. Understand active and passive health checks.
3. Learn SSL/TLS termination using Nginx.
4. Explore Docker health checks and container restart policies.
5. Understand sticky sessions and shared session storage using Redis.
6. Introduce Prometheus and Grafana for application and container monitoring.
7. Explore Docker Compose to manage Nginx and multiple application containers together.