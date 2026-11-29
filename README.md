# Professional IT Portfolio: Muhammad Shahroz

Personal portfolio website for **Parallel and Distributed Computing** (Department of Software Engineering, University of Sindh, Jamshoro). Built with plain HTML, CSS and JavaScript. No build step needed.

- Live website: `https://your-project.vercel.app` (replace after deployment)
- Repository: `https://github.com/shahrozmughall-gif/portfolio`

## Sections
Home, About, Career Objective, Education, Technical Skills, Projects, Case Study, Experience, Certifications, Achievements, Resume/CV, GitHub & Profiles, Specializations, Tools & Process, Availability, Contact, Navigation & Footer.

## Project structure
```
index.html
style.css
script.js
assets/
  cv.pdf          <- CV (replace/update when needed)
  profile.svg     <- replace with your photo (profile.jpg) and update index.html
  project1-4.svg  <- project illustrations
projects/
  parallel-matrix-multiplication/   (C++)
  distributed-word-count/           (Python)
  cpu-scheduler-simulator/          (C++)
  task-manager/                     (HTML/CSS/JS, also a live demo on the site)
```

## Run locally
Open `index.html` in a browser, or run a small server:
```
python -m http.server 8000
```
then visit http://localhost:8000

## Deploy (Vercel or Netlify)
1. Push this folder to a public GitHub repository.
2. Vercel/Netlify: **Import from Git**, select the repository.
3. Framework preset: **Other**, build command: empty, output/publish directory: `.` (root).
4. Deploy, then test the live URL in an incognito window.

## Credits
Design and code written for this course activity and customized with my own content. No secrets or private data are stored in this repository.
