# OSLearningLab server

A web server written from scratch in C, using only operating system calls:
no web framework and no HTTP library. It will serve the OSLearningLab study site.

## Milestones

- [x] 1. A TCP server that accepts a connection and replies
- [ ] 2. A valid HTTP response a browser can display
- [ ] 3. Read and parse the browser's request
- [ ] 4. Serve real files from a folder
- [ ] 5. Content types, 404 pages and safe paths
- [ ] 6. Keep-alive: several requests on one connection
- [ ] 7. A thread pool fed by a bounded buffer
- [ ] 8. gzip compression, written from the RFCs
- [ ] 9. Tests, fuzzing and benchmarks
