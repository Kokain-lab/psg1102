package main

import (
	"encoding/json"
	"fmt"
	"math"
	"os"
	"reflect"

	"psg1102r1"
)

type cases struct {
	Lines []struct {
		Text  string `json:"text"`
		Lines []struct {
			Text    string `json:"text"`
			Tabs    int    `json:"tabs"`
			Justify bool   `json:"justify"`
		} `json:"lines"`
	} `json:"lines"`
	Width []struct {
		Available float64 `json:"available"`
		Tabs      int     `json:"tabs"`
		TabWidth  float64 `json:"tabWidth"`
		Out       float64 `json:"out"`
	} `json:"width"`
	Spacing []struct {
		Width   float64 `json:"width"`
		Natural float64 `json:"natural"`
		Gaps    int     `json:"gaps"`
		Out     float64 `json:"out"`
	} `json:"spacing"`
	Sinister []struct {
		X0    float64 `json:"x0"`
		Y0    float64 `json:"y0"`
		Width float64 `json:"width"`
		Mode  string  `json:"mode"`
		Line  int     `json:"line"`
		X     float64 `json:"x"`
		Y     float64 `json:"y"`
	} `json:"sinister"`
	Scaling []struct {
		Width   float64 `json:"width"`
		Letters float64 `json:"letters"`
		Spaces  float64 `json:"spaces"`
		Gaps    int     `json:"gaps"`
		K       float64 `json:"k"`
		S       float64 `json:"s"`
	} `json:"scaling"`
	Cursive []struct {
		Width   float64 `json:"width"`
		Natural float64 `json:"natural"`
		Joins   int     `json:"joins"`
		Gaps    int     `json:"gaps"`
		Spaces  int     `json:"spaces"`
		Unit    float64 `json:"unit"`
		Per     int     `json:"per"`
		Rem     int     `json:"rem"`
		Spacing float64 `json:"spacing"`
	} `json:"cursive"`
	Properties map[string]interface{} `json:"properties"`
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("go:", err)
		os.Exit(1)
	}
	var c cases
	if err := json.Unmarshal(data, &c); err != nil {
		fmt.Println("go:", err)
		os.Exit(1)
	}
	bad := 0
	for _, l := range c.Lines {
		want := []psg1102r1.Psg1102r1_B_b__Line{}
		for _, w := range l.Lines {
			want = append(want, psg1102r1.Psg1102r1_B_b__Line{Text: w.Text, Tabs: w.Tabs, Justify: w.Justify})
		}
		got := psg1102r1.Psg1102r1_B_b__Setting_of_the_Line(l.Text)
		if !reflect.DeepEqual(got, want) {
			bad++
			fmt.Printf("lines %q %v\n", l.Text, got)
		}
	}
	for _, w := range c.Width {
		if math.Abs(psg1102r1.Psg1102r1_B_b__Width(w.Available, w.Tabs, w.TabWidth)-w.Out) > 1e-9 {
			bad++
			fmt.Println("width", w)
		}
	}
	for _, s := range c.Spacing {
		if math.Abs(psg1102r1.Psg1102r1_B_b__Spacing(s.Width, s.Natural, s.Gaps)-s.Out) > 1e-9 {
			bad++
			fmt.Println("spacing", s)
		}
	}
	for _, s := range c.Sinister {
		x, y, ok := psg1102r1.Psg1102r1_B_b__Sinister_End(s.X0, s.Y0, s.Width, s.Mode, s.Line)
		if !ok || math.Abs(x-s.X) > 1e-9 || math.Abs(y-s.Y) > 1e-9 {
			bad++
			fmt.Println("sinister", s)
		}
	}
	for _, s := range c.Scaling {
		k, x := psg1102r1.Psg1102r1_B_b__Proportional_Scaling(s.Width, s.Letters, s.Spaces, s.Gaps)
		if math.Abs(k-s.K) > 1e-9 || math.Abs(x-s.S) > 1e-9 {
			bad++
			fmt.Println("scaling", s)
		}
	}
	for _, s := range c.Cursive {
		per, rem, spacing := psg1102r1.Psg1102r1_B_b__Cursive_Justification(s.Width, s.Natural, s.Joins, s.Gaps, s.Spaces, s.Unit)
		if per != s.Per || rem != s.Rem || math.Abs(spacing-s.Spacing) > 1e-9 {
			bad++
			fmt.Println("cursive", s)
		}
	}
	for k, v := range c.Properties {
		ok := false
		if k == "count" {
			ok = float64(len(psg1102r1.Psg1102r1_Table_B_3__Properties)) == v.(float64)
		} else {
			for _, p := range psg1102r1.Psg1102r1_Table_B_3__Properties {
				if p[0] == k {
					ok = p[1] == v.(string)
					break
				}
			}
		}
		if !ok {
			bad++
			fmt.Println("property", k)
		}
	}
	if bad > 0 {
		fmt.Printf("go: %d failed\n", bad)
		os.Exit(1)
	}
	fmt.Println("go: ok")
}
