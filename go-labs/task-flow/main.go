package main

import (
	"encoding/json"
	"log"
	"net/http"
	"strconv"
	"strings"
	"sync"
	"time"
)

type JobStatus string

const (
	StatusQueued    JobStatus = "queued"
	StatusRunning   JobStatus = "running"
	StatusCompleted JobStatus = "completed"
	StatusFailed    JobStatus = "failed"
)

type Job struct {
	ID        int       `json:"id"`
	Type      string    `json:"type"`
	Status    JobStatus `json:"jobStatus"`
	CreatedAt time.Time `json:"createdAt"`
}

var (
	jobs   = make(map[int]Job)
	nextID = 1
	mu     sync.Mutex
)

type CreateJobRequest struct {
	Type string `json:"type"`
}

func sendJson(w http.ResponseWriter, status int, data any) {
	w.Header().Set("Content-Type", "application/json")
	w.WriteHeader(status)

	err := json.NewEncoder(w).Encode(data)

	if err != nil {
		log.Println("JSON encoding failed:", err)
	}
}

func healthHandler(w http.ResponseWriter, r *http.Request) {
	response := map[string]string{
		"status":  "healthy",
		"service": "task-flow",
	}
	sendJson(w, http.StatusOK, response)
}

func createJobHandler(w http.ResponseWriter, r *http.Request) {
	var req CreateJobRequest

	err := json.NewDecoder(r.Body).Decode(&req)

	if err != nil {
		sendJson(w, http.StatusBadRequest, map[string]string{
			"message": "Invalid JSON request",
		})
		return
	}

	req.Type = strings.TrimSpace(req.Type)

	if req.Type == "" {
		sendJson(w, http.StatusBadRequest, map[string]string{
			"message": "Job type is required",
		})
		return
	}
	mu.Lock()

	job := Job{
		ID:        nextID,
		Type:      req.Type,
		Status:    StatusQueued,
		CreatedAt: time.Now().UTC(),
	}

	jobs[nextID] = job
	nextID++

	mu.Unlock()

	sendJson(w, http.StatusAccepted, job)
}

func getJobHandler(w http.ResponseWriter, r *http.Request) {
	id := r.PathValue("id")

	convID, err := strconv.Atoi(id)

	if err != nil || convID <= 0 {
		sendJson(w, http.StatusBadRequest, map[string]string{
			"message": "Invalid job ID",
		})
		return
	}

	mu.Lock()

	requestJob, exists := jobs[convID]

	mu.Unlock()

	if !exists {
		sendJson(w, http.StatusNotFound, map[string]string{
			"message": "Job not found",
		})
		return
	}

	sendJson(w, http.StatusOK, requestJob)
}
func getAllJobs(w http.ResponseWriter, r *http.Request) {

	mu.Lock()

	allJobs := make([]Job, 0, len(jobs))

	for _, job := range jobs {
		allJobs = append(allJobs, job)
	}

	mu.Unlock()

	sendJson(w, http.StatusOK, allJobs)
}
func main() {

	http.HandleFunc("GET /health", healthHandler)

	http.HandleFunc("POST /jobs", createJobHandler)

	http.HandleFunc("GET /jobs", getAllJobs)

	http.HandleFunc("GET /jobs/{id}", getJobHandler)

	log.Println("TaskFlow running on port 8000")

	log.Fatal(http.ListenAndServe(":8000", nil))
}
