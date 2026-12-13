package models

import (
	"time"
)

type Job struct {
	ID        int       `json:"id"`
	Type      string    `json:"type"`
	Status    JobStatus `json:"status"`
	CreatedAt time.Time `json:"created_at"`
}
