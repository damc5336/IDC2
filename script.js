// Marks image/video slots whose file is missing so CSS can show a labeled
// placeholder (data-placeholders="show") or hide the slot ("hide").
(function () {
  function markMissing(el) {
    var fig = el.closest("[data-slot]");
    if (fig) fig.classList.add("is-missing");
  }

  document.querySelectorAll("[data-slot] img").forEach(function (img) {
    if (img.complete && img.naturalWidth === 0) markMissing(img);
    img.addEventListener("error", function () { markMissing(img); });
  });

  document.querySelectorAll("[data-slot] video").forEach(function (video) {
    var sources = video.querySelectorAll("source");
    var last = sources[sources.length - 1];
    if (last) last.addEventListener("error", function () { markMissing(video); });
    if (video.networkState === HTMLMediaElement.NETWORK_NO_SOURCE) markMissing(video);
  });
})();
