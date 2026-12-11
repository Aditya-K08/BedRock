package main

import (
	"encoding/json"
	"fmt"
	"log"
	"net/http"
	"strconv"
)

type CalciRes struct {
	Operation string `json:"operation"`
	A         int    `json:"a"`
	B         int    `json:"b"`
	Result    int    `json:"result"`
}

func SendJsonResponse(w http.ResponseWriter, status int, data any) {
	w.Header().Set("Content-Type", "application/json")
	w.WriteHeader(status)

	err := json.NewEncoder(w).Encode(data)

	if err != nil {
		log.Println("JSON encoding failed:", err)
	}
}

func getNumbers(r *http.Request) (int, int, error) {

	a, err := strconv.Atoi(r.URL.Query().Get("numa"))

	if err != nil {
		return 0, 0, fmt.Errorf("numa is isnt valid integer")
	}

	b, err := strconv.Atoi(r.URL.Query().Get("numb"))

	if err != nil {
		return 0, 0, fmt.Errorf("numb is isnt valid integer")
	}

	return a, b, nil

}

func dynamicAdd(w http.ResponseWriter, r *http.Request) {
	a, b, err := getNumbers(r)

	if err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}

	response := CalciRes{
		Operation: "Addition",
		A:         a,
		B:         b,
		Result:    a + b,
	}

	SendJsonResponse(w, http.StatusOK, response)
}
func dynamicSub(w http.ResponseWriter, r *http.Request) {
	a, b, err := getNumbers(r)

	if err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}

	response := CalciRes{
		Operation: "Subtraction",
		A:         a,
		B:         b,
		Result:    a - b,
	}

	SendJsonResponse(w, http.StatusOK, response)
}

func dynamicMul(w http.ResponseWriter, r *http.Request) {
	a, b, err := getNumbers(r)

	if err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}

	response := CalciRes{
		Operation: "Multiply",
		A:         a,
		B:         b,
		Result:    a * b,
	}

	SendJsonResponse(w, http.StatusOK, response)
}

func dynamicDiv(w http.ResponseWriter, r *http.Request) {
	a, b, err := getNumbers(r)

	if err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}

	if b == 0 {
		fmt.Fprintln(w, " Invalid Input cannot divide by zero")
		return
	}
	response := CalciRes{
		Operation: "Divide",
		A:         a,
		B:         b,
		Result:    a / b,
	}

	SendJsonResponse(w, http.StatusOK, response)
}

func main() {

	fmt.Println("Backend")
	http.HandleFunc("/add", dynamicAdd)
	http.HandleFunc("/sub", dynamicSub)
	http.HandleFunc("/mul", dynamicMul)
	http.HandleFunc("/div", dynamicDiv)

	log.Fatal(http.ListenAndServe(":8000", nil))
}
