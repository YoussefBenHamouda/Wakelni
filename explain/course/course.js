document.body.classList.add("js");
document.querySelectorAll(".stepper").forEach(function (s) {
  var steps = s.querySelectorAll(".step"), i = 0;
  var back = s.querySelector(".back"), next = s.querySelector(".next"), all = s.querySelector(".all");
  function show() {
    steps.forEach(function (e, j) { e.classList.toggle("on", j === i); });
    back.disabled = i === 0;
    next.disabled = i === steps.length - 1;
    s.querySelector(".count").textContent = (i + 1) + " / " + steps.length;
  }
  back.onclick = function () { i--; show(); };
  next.onclick = function () { i++; show(); };
  all.onclick = function () {
    s.classList.toggle("showall");
    all.textContent = s.classList.contains("showall") ? "One step at a time" : "Show all steps";
  };
  show();
});
document.querySelectorAll("dl.notes dt").forEach(function (dt) {
  var pair = dt.closest(".pair");
  if (!pair) return;
  var r = dt.dataset.lines.split("-"), a = +r[0], b = +(r[1] || r[0]);
  function mark(on) {
    pair.querySelectorAll(".ln").forEach(function (l) {
      var n = +l.dataset.n;
      if (n >= a && n <= b) l.classList.toggle("on", on);
    });
  }
  dt.onmouseenter = function () { mark(true); };
  dt.onmouseleave = function () { mark(false); };
});
