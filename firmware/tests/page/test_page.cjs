const { chromium } = require('playwright'); const fs = require('fs'); const html = fs.readFileSync(process.argv[2],'utf8');
let ko = 0; const ver = (c, m) => { console.log((c ? 'ok    ' : 'ECHEC ') + m); if (!c) ko++; };
(async () => {
  const b = await chromium.launch(); const ctx = await b.newContext({ viewport: { width: 390, height: 844 }, hasTouch: true, isMobile: true }); const pg = await ctx.newPage();
  const v = [], o = [], a81 = []; const err = []; pg.on('pageerror', e => err.push(String(e)));
  let muet = false, regl = 0;
  await pg.route('**/*', async r => { const u = new URL(r.request().url());
    if (u.port === '81') { a81.push(Date.now()); return r.fulfill({ status: 204 }); }
    if (u.pathname === '/') return r.fulfill({ contentType: 'text/html; charset=utf-8', body: html });
    if (muet) return;                                           // serveur web bloque : jamais de reponse
    if (u.pathname === '/v') v.push({ t: Date.now(), x: +u.searchParams.get('x'), y: +u.searchParams.get('y'), w: +u.searchParams.get('w') });
    if (u.pathname === '/r') { regl++; return r.fulfill({ contentType: 'text/plain; charset=utf-8', body: 'Sens inversés : aucun\n18 sens validés : NON\nÉchelle : MG90S 10.0, MG92B 10.0 µs par degré\nHorloge du PCA9685 : 25.00 MHz\nSeuils : ventre 0.90 A (usine), debout 1.70 A (usine), marche 3.00 A (usine)\nDécalages (hanche, fémur, genou) :\navant gauche : +0, +0, +0' }); }
    if (u.pathname === '/o') o.push(u.search);
    return r.fulfill({ contentType: 'text/plain; charset=utf-8', body: 'État : debout\nBatterie : 6.62 V   Courant : 1.1 A\nInclinaison : 2°' }); });
  await pg.goto('http://192.168.4.1/'); await pg.waitForTimeout(500); const der = () => v[v.length - 1];
  ver(v.length >= 2 && der().x === 0, 'vitesses envoyees, nulles au repos'); ver(await pg.locator('#g').count() === 0, 'choix de l allure rapide absent');
  const ev = (sel, type, x, y, id) => pg.evaluate(([sel, type, x, y, id]) => { const e = document.querySelector(sel); if (type === 'pointerdown') e.setPointerCapture = () => {}; const r = e.getBoundingClientRect(); e.dispatchEvent(new PointerEvent(type, { bubbles: true, pointerId: id, clientX: r.left + x * r.width, clientY: r.top + y * r.height })); }, [sel, type, x, y, id]);
  const att = () => pg.waitForTimeout(400);
  for (const fin of ['pointerup', 'pointercancel', 'lostpointercapture']) {
    await ev('#p', 'pointerdown', .5, .05, 5); await att(); ver(der().x > .8, 'joystick avant'); await ev('#p', 'pointermove', .5, .9, 9); await att(); ver(der().x > .8, 'deuxieme doigt ignore'); await ev('#p', fin, .5, .05, 5); await att(); ver(der().x === 0, 'joystick : ' + fin + ' = arret'); }
  for (const fin of ['pointerup', 'pointercancel', 'lostpointercapture', 'change', 'blur']) {
    await pg.evaluate(() => { const w = document.querySelector('#w'); w.value = 80; w.dispatchEvent(new Event('input')); }); await att(); ver(der().w < -.7, 'rotation'); await pg.evaluate(f => document.querySelector('#w').dispatchEvent(new Event(f)), fin); await att(); ver(der().w === 0 && await pg.inputValue('#w') === '0', 'rotation : ' + fin + ' = arret, curseur a 0'); }
  for (const fin of ['blur', 'pagehide']) { await ev('#p', 'pointerdown', .5, .05, 5); await att(); const n = v.length; await pg.evaluate(f => window.dispatchEvent(new Event(f)), fin); await pg.waitForTimeout(60); ver(v.slice(n).some(q => q.x === 0), 'fenetre : ' + fin + ' = arret envoye aussitot'); await att(); ver(der().x === 0, 'reste arrete'); }
  await pg.locator('summary').nth(0).click(); ver(await pg.locator('#nv button').count() === 12, 'mise a niveau : 6 pattes, 2 boutons chacune'); await pg.locator('#nv div', { hasText: 'Arrière droite' }).locator('button').nth(0).click(); await att(); ver(o[o.length - 1] === '?c=trim&l=5&j=1&d=-0.5', 'descendre : femur, -0,5 degre'); await pg.locator('#nv div', { hasText: 'Milieu gauche' }).locator('button').nth(1).click(); await att(); ver(o[o.length - 1] === '?c=trim&l=1&j=1&d=0.5', 'monter : femur, +0,5 degre'); await pg.locator('#sn').click(); await att(); ver(o[o.length - 1] === '?c=sauver', 'mise a niveau enregistree'); if (process.argv[5]) await pg.screenshot({ path: process.argv[5], fullPage: true });
  await pg.locator('summary').nth(1).click(); await ev('#c', 'pointerdown', .5, .5, 1); await pg.waitForTimeout(700); await ev('#c', 'pointerup', .5, .5, 1); await pg.waitForTimeout(1800); ver(!o.some(q => q.includes('centrer')), 'centrer : appui bref ignore');
  await ev('#c', 'pointerdown', .5, .5, 1); await pg.waitForTimeout(2300); ver(o.filter(q => q.includes('centrer')).length === 1, 'centrer : appui de 2 s'); await ev('#c', 'pointerup', .5, .5, 1);
  await pg.locator('#a').click(); await att(); ver(o.filter(q => q === '?c=enlair').length === 1, 'essai pattes en l air : un ordre par appui');
  await pg.locator('#i').click(); await att(); ver(o.filter(q => q === '?c=courant').length === 1, 'reglage du seuil a l arret : un ordre par appui');
  await pg.locator('#ma').click(); await att(); ver(o.filter(q => q === '?c=marche').length === 1, 'reglage du seuil de marche : un ordre par appui');
  await pg.locator('#l').selectOption('1'); await pg.locator('#j').selectOption('1');
  const clic = async (sel, ok) => { let m = ''; pg.once('dialog', d => { m = d.message(); ok ? d.accept() : d.dismiss(); }); const n = o.length; await pg.locator(sel).click(); await att(); return { m, envoyes: o.slice(n) }; };
  let c = await clic('#in', false); ver(c.m === 'Inverser Milieu gauche, fémur ?' && c.envoyes.length === 0, 'inverser : nomme le servo, refus sans effet');
  const n0 = regl; c = await clic('#in', true); ver(c.envoyes.join() === '?c=inverser&l=1&j=1', 'inverser : le servo choisi, une fois'); await att(); ver(regl > n0 && (await pg.textContent('#me')).includes('validés : NON'), 'reglages en memoire relus apres un changement');
  c = await clic('#se', false); ver(c.m && c.envoyes.length === 0, 'valider les sens : confirmation demandee');
  await pg.evaluate(() => t(5)); await att(); ver(o[o.length - 1] === '?c=trim&l=1&j=1&d=5', '+5 degres'); await pg.locator('#ze').click(); await att(); ver(o[o.length - 1] === '?c=zero&l=1&j=1', 'bouton 0');
  ver(await pg.inputValue('#mm') === '52', 'echelle : 52 mm propose'); await pg.locator('#mm').selectOption('50'); c = await clic('#ec', true); ver(c.m === 'Échelle des MG92B : 50 mm ?' && c.envoyes.join() === '?c=echelle&j=1&v=50', 'echelle : modele et mesure');
  for (const [id, v] of [['#hp', '1'], ['#hm', '-1']]) { c = await clic(id, false); ver(/calage des pattes/.test(c.m) && c.envoyes.length === 0, 'horloge ' + v + ' : confirmation, refus sans effet'); c = await clic(id, true); ver(c.envoyes.join() === '?c=horloge&v=' + v, 'horloge ' + v + ' : un cran une fois confirme'); }
  c = await clic('#us', false); ver(c.m && c.envoyes.length === 0, 'reglages d usine : refus sans effet'); c = await clic('#us', true); ver(c.envoyes.join() === '?c=usine', 'reglages d usine : une fois confirme');
  if (process.argv[4]) await pg.screenshot({ path: process.argv[4], fullPage: true });
  await pg.locator('summary').nth(2).click(); let boite = 0; pg.once('dialog', d => { boite++; d.dismiss(); }); await pg.locator('#x').click(); await att(); ver(boite === 1 && !o.some(q => q.includes('essai')), 'essai de coupure : confirmation, refus sans effet');
  pg.once('dialog', d => d.accept()); await pg.locator('#x').click(); await att(); ver(o.filter(q => q.includes('essai')).length === 1, 'essai de coupure : envoye une fois confirme'); ver((await pg.textContent('main')).includes('Firmware v6'), 'version du firmware affichee');
  for (const [id, cde] of [['#mu', 'muet'], ['#fi', 'fige']]) { c = await clic(id, false); ver(c.m && c.envoyes.length === 0, cde + ' : refus sans effet'); c = await clic(id, true); ver(c.envoyes.join() === '?c=' + cde, cde + ' : envoye une fois confirme'); }
  ver(await pg.evaluate(() => document.documentElement.scrollWidth <= 390), 'aucun debordement en largeur (390 px)');
  muet = true; await pg.waitForTimeout(300); const t0 = await pg.evaluate(() => Date.now()); await ev('#stop', 'pointerdown', .5, .5, 1); await pg.waitForTimeout(300); ver(a81.length === 1, 'arret : port 81 joint alors que le serveur web ne repond plus'); console.log('       delai cote page : ' + (a81[0] - t0) + ' ms');
  ver(err.length === 0, 'aucune erreur de script ' + err.join(' ')); muet = false; await pg.waitForTimeout(900); await pg.screenshot({ path: process.argv[3], fullPage: true }); await b.close(); console.log(ko ? ko + ' ECHEC(S)' : 'TOUS PASSENT'); process.exit(ko ? 1 : 0);
})();
