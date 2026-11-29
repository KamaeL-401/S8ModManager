(() => {
  const map = document.querySelector("#tech-map");
  const entries = new Map(Array.from(document.querySelectorAll("#catalog .tech-entry"), entry =>
    [entry.id, entry]));
  const markers = new Map(Array.from(map.querySelectorAll("[data-marker]"), marker =>
    [marker.dataset.marker, marker]));
  const search = document.querySelector("#tech-search");
  const matches = document.querySelector("#matches");
  const count = document.querySelector("#match-count");
  const selected = document.querySelector("#tech-selected");
  const lines = document.querySelector("#prior-lines");
  const ring = document.querySelector("#focus-ring");
  const caption = document.createElementNS(map.namespaceURI, "text");
  caption.setAttribute("class", "map-label");
  caption.setAttribute("aria-hidden", "true");
  map.append(caption);
  const wrapper = map.parentElement;
  const controls = document.createElement("div");
  controls.className = "tree-controls";
  wrapper.before(controls);
  const lineage = document.createElement("select");
  lineage.setAttribute("aria-label", "세력별 기법 표식");
  const lineageLabel = document.createElement("label");
  lineageLabel.append("세력별 표식 ", lineage);
  controls.append(lineageLabel);
  for (const [value, name] of Object.entries({
    common: "공통 기법", cao: "조씨 · 둔전제", yuan: "원씨 · 동원술", liang: "양주 · 맹습돌격",
    liu: "유씨 · 한실부흥", "unique-fortified-hq": "창업 · 본진강화",
    "unique-stratagem-stockpile": "창업 · 비책비축", "unique-benevolent-rule": "창업 · 안민정치"
  })) lineage.add(new Option(name, value));
  const variants = Array.from(entries.values()).filter(entry => entry.dataset.lineage);
  function paintLineage() {
    for (const variant of variants) {
      const marker = markers.get(variant.dataset.base);
      const active = variant.dataset.lineage === lineage.value;
      const entry = active ? variant : entries.get("node-" + variant.dataset.base);
      marker.querySelector(".stamp").setAttribute("viewBox", active ? variant.dataset.view : marker.dataset.view);
      marker.setAttribute("href", "#" + entry.id);
      marker.setAttribute("aria-label", entry.dataset.name + " " + entry.dataset.grid);
      marker.querySelector("title").textContent = entry.dataset.name;
    }
  }
  lineage.addEventListener("change", () => {
    paintLineage();
    const variant = variants.find(entry => entry.dataset.lineage === lineage.value);
    const base = map.querySelector("[aria-current=true]").dataset.marker;
    const entry = variant || entries.get("node-" + base);
    history.pushState(null, "", "#" + entry.id);
    show(entry);
  });
  const grid = document.createElement("button");
  grid.type = "button";
  grid.textContent = "격자 표시";
  grid.setAttribute("aria-pressed", "false");
  grid.addEventListener("click", () => {
    const visible = map.classList.toggle("with-grid");
    grid.setAttribute("aria-pressed", String(visible));
    grid.textContent = visible ? "격자 숨기기" : "격자 표시";
  });
  controls.append(grid);
  const zoom = document.createElement("button");
  zoom.type = "button";
  zoom.className = "map-zoom";
  zoom.setAttribute("aria-pressed", "false");
  zoom.textContent = "위치도 확대";
  controls.append(zoom);
  function centerSelection() {
    if (wrapper.classList.contains("zoomed")) {
      const scale = map.getBoundingClientRect().width / 1920;
      wrapper.scrollLeft = Number(ring.getAttribute("cx")) * scale - wrapper.clientWidth / 2;
    }
  }
  function setZoom(active) {
    wrapper.classList.toggle("zoomed", active);
    zoom.setAttribute("aria-pressed", String(active));
    zoom.textContent = active ? "전체 위치도 보기" : "위치도 확대";
    centerSelection();
  }
  zoom.addEventListener("click", () => setZoom(!wrapper.classList.contains("zoomed")));
  setZoom(window.matchMedia("(max-width: 630px)").matches);
  const coordinates = circle => ["cx", "cy"].map(attr => circle.getAttribute(attr));
  const normalize = value => value.normalize("NFC").replace(/\s+/g, "").toLowerCase();

  function show(entry) {
    if (entry.dataset.lineage) lineage.value = entry.dataset.lineage;
    else if (variants.some(variant => variant.dataset.base === entry.dataset.base && variant.dataset.lineage === lineage.value)) lineage.value = "common";
    paintLineage();
    for (const marker of markers.values()) marker.removeAttribute("aria-current");
    const marker = markers.get(entry.dataset.base);
    marker.setAttribute("aria-current", "true");
    const [x, y] = coordinates(marker.querySelector("circle"));
    ring.setAttribute("cx", x);
    ring.setAttribute("cy", y);
    ring.setAttribute("visibility", "visible");
    caption.setAttribute("x", Math.max(215, Math.min(1705, Number(x))));
    caption.setAttribute("y", Number(y) < 95 ? Number(y) + 65 : Number(y) - 39);
    caption.textContent = entry.dataset.name;
    centerSelection();
    for (const route of lines.children) {
      route.classList.toggle("visible-route", route.dataset.route === entry.dataset.base);
    }
    const detail = entry.cloneNode(true);
    detail.removeAttribute("id");
    for (const link of detail.querySelectorAll('a[href^="#node-"]')) {
      const base = link.getAttribute("href").slice(6);
      const variant = variants.find(item => item.dataset.base === base && item.dataset.lineage === lineage.value);
      if (variant && variant.id !== entry.id) {
        link.href = "#" + variant.id;
        link.textContent = variant.dataset.name;
      }
    }
    const heading = document.createElement("h3");
    heading.append(...detail.querySelector("h4").childNodes);
    detail.querySelector("h4").replaceWith(heading);
    selected.replaceChildren(detail);
  }

  function resetSearch() {
    search.value = "";
    matches.replaceChildren();
    count.textContent = "";
  }

  function showFromUrl(scroll) {
    const entry = entries.get(location.hash.slice(1));
    if (entry) {
      show(entry);
      if (scroll) document.querySelector(".map-wrap").scrollIntoView({block: "start"});
    } else {
      show(entries.get("node-water-tier2-market-administration"));
    }
  }

  document.addEventListener("click", event => {
    if (event.button !== 0 || event.ctrlKey || event.metaKey || event.shiftKey || event.altKey) return;
    const link = event.target.closest('a[href^="#node-"]');
    if (!link) return;
    const id = link.getAttribute("href");
    const entry = entries.get(id.slice(1));
    if (!entry) return;
    event.preventDefault();
    const fromMap = map.contains(link);
    if (location.hash !== id) history.pushState(null, "", id);
    resetSearch();
    show(entry);
    if (!fromMap) document.querySelector(".map-wrap").scrollIntoView({block: "start"});
    const heading = selected.querySelector("h3");
    heading.tabIndex = -1;
    heading.focus({preventScroll: true});
  });

  search.addEventListener("input", () => {
    matches.replaceChildren();
    const query = normalize(search.value);
    if (!query) {
      count.textContent = "";
      return;
    }
    const found = Array.from(entries.values()).filter(entry => normalize(entry.dataset.search).includes(query));
    count.textContent = found.length ? `검색 결과 ${found.length}개` : "일치하는 기법이나 시설이 없습니다.";
    for (const entry of found) {
      const link = document.createElement("a");
      link.href = "#" + entry.id;
      link.textContent = entry.dataset.name + " · " + entry.dataset.grid;
      matches.append(link);
    }
  });
  search.addEventListener("keydown", event => {
    if (event.key === "Enter" && !event.isComposing && matches.childElementCount === 1) {
      matches.firstElementChild.click();
    }
  });
  window.addEventListener("hashchange", () => showFromUrl(true));
  document.querySelector(".map-tools").hidden = false;
  showFromUrl(false);
  if (entries.has(location.hash.slice(1))) {
    window.addEventListener("load", () => document.querySelector(".map-wrap").scrollIntoView({block: "start"}), {once: true});
  }
})();
