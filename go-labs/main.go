package main

import (
	"fmt"
	"log"
	"net/http"
)

func dynamicRouter(w http.ResponseWriter, r *http.Request) {
	name := r.URL.Query().Get("name")
	fmt.Fprintln(w, "Hello are you", name)
}

func main() {
	fmt.Println("Server started")

	http.HandleFunc("/greet", dynamicRouter)
	log.Fatal(http.ListenAndServe(":8000", nil))
}
