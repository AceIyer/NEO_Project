import * as THREE from 'three';
import { OrbitControls } from 'three/addons/controls/OrbitControls.js';


const AU_TO_THREE_SCALE = 800;

let wasmInstance = null;
let asteroidCount = 5000;
let asteroidPoints = null;
let focusedIndex = -1;

let detailedRockMesh = null;

let mousePX = 0;
let mousePY = 0;


const scene = new THREE.Scene();
scene.background = new THREE.Color(0x000005);

const camera = new THREE.PerspectiveCamera(
    75,
    window.innerWidth / window.innerHeight,
    1,
    200000
);

camera.position.set(1200, 1200, 2000);
camera.lookAt(0, 0, 0);

const renderer = new THREE.WebGLRenderer({ antialias: true });
renderer.setSize(window.innerWidth, window.innerHeight);
renderer.setPixelRatio(window.devicePixelRatio);
renderer.outputColorSpace = THREE.SRGBColorSpace;

document.body.appendChild(renderer.domElement);

const controls = new OrbitControls(camera, renderer.domElement);
controls.enableDamping = true;
controls.target.set(0, 0, 0);


scene.add(new THREE.AxesHelper(500));

const debugSphere = new THREE.Mesh(
    new THREE.SphereGeometry(50, 32, 32),
    new THREE.MeshBasicMaterial({ color: 0xff0000 })
);
scene.add(debugSphere);


function createStars() {
    const starCoords = [];

    for (let i = 0; i < 8000; i++) {
        starCoords.push(
            THREE.MathUtils.randFloatSpread(100000),
            THREE.MathUtils.randFloatSpread(100000),
            THREE.MathUtils.randFloatSpread(100000)
        );
    }

    const starGeo = new THREE.BufferGeometry();
    starGeo.setAttribute(
        'position',
        new THREE.Float32BufferAttribute(starCoords, 3)
    );

    const starMat = new THREE.PointsMaterial({
        color: 0xffffff,
        size: 1,
        sizeAttenuation: false
    });

    scene.add(new THREE.Points(starGeo, starMat));
}
createStars();

const rockGeo = new THREE.IcosahedronGeometry(10, 1);
const rockMat = new THREE.MeshStandardMaterial({
    color: 0xaaaaaa,
    roughness: 0.9,
    flatShading: true
});

detailedRockMesh = new THREE.Mesh(rockGeo, rockMat);
detailedRockMesh.visible = false;
scene.add(detailedRockMesh);


function createAsteroidCloud(count) {

    const geometry = new THREE.BufferGeometry();
    const positions = new Float32Array(count * 3);

    // Force first asteroid visible for sanity
    positions[0] = 400;
    positions[1] = 0;
    positions[2] = 0;

    geometry.setAttribute(
        'position',
        new THREE.BufferAttribute(positions, 3)
    );

    asteroidPoints = new THREE.Points(
        geometry,
        new THREE.PointsMaterial({
            color: 0xcccccc,
            size: 12,
            sizeAttenuation: true
        })
    );

    scene.add(asteroidPoints);
}


const raycaster = new THREE.Raycaster();
const mouse = new THREE.Vector2();
const label = document.getElementById('asteroid-label');

window.addEventListener('mousemove', (e) => {
    mouse.x = (e.clientX / window.innerWidth) * 2 - 1;
    mouse.y = -(e.clientY / window.innerHeight) * 2 + 1;
    mousePX = e.clientX;
    mousePY = e.clientY;
});

window.addEventListener('click', () => {

    if (!asteroidPoints) return;

    raycaster.setFromCamera(mouse, camera);
    raycaster.params.Points.threshold = 15;

    const intersects = raycaster.intersectObject(asteroidPoints);

    if (intersects.length > 0) {
        focusedIndex = intersects[0].index;
        detailedRockMesh.visible = true;
    } else {
        focusedIndex = -1;
        detailedRockMesh.visible = false;
        controls.target.set(0, 0, 0);
    }
});


async function loadWasm() {

    try {
        wasmInstance = await Module();
        wasmInstance.initSim();

        const count = wasmInstance.getAsteroidCount
            ? wasmInstance.getAsteroidCount()
            : 5000;

        asteroidCount = count > 0 ? count : 5000;

    } catch (e) {
        console.warn("WASM failed — using fallback asteroid shell.");
    }

    createAsteroidCloud(asteroidCount);
}


function animate() {
    requestAnimationFrame(animate);

    if (asteroidPoints) {

        let wasmPositions = null;

        if (wasmInstance && wasmInstance.HEAPF64) {
            wasmInstance.updateAstPositions(wasmInstance.getCurrentJD());

            wasmPositions = new Float64Array(
                wasmInstance.HEAPF64.buffer,
                wasmInstance.getArrayPtr(),
                asteroidCount * 3
            );
        }

        const renderPositions =
            asteroidPoints.geometry.attributes.position.array;

        for (let i = 0; i < asteroidCount; i++) {

            const idx = i * 3;

            if (!wasmPositions ||
                wasmPositions[idx] === 0 &&
                wasmPositions[idx + 1] === 0 &&
                wasmPositions[idx + 2] === 0) {

                //  spherical shell
                const phi = Math.acos(-1 + (2 * i) / asteroidCount);
                const theta = Math.sqrt(asteroidCount * Math.PI) * phi;
                const r = 700 + (i % 200);

                renderPositions[idx]     = r * Math.cos(theta) * Math.sin(phi);
                renderPositions[idx + 1] = r * Math.sin(theta) * Math.sin(phi);
                renderPositions[idx + 2] = r * Math.cos(phi);

            } else {

                renderPositions[idx]     = wasmPositions[idx] * AU_TO_THREE_SCALE;
                renderPositions[idx + 1] = wasmPositions[idx + 1] * AU_TO_THREE_SCALE;
                renderPositions[idx + 2] = wasmPositions[idx + 2] * AU_TO_THREE_SCALE;
            }

            if (i === focusedIndex) {
                detailedRockMesh.position.set(
                    renderPositions[idx],
                    renderPositions[idx + 1],
                    renderPositions[idx + 2]
                );
                detailedRockMesh.rotation.y += 0.01;
                controls.target.lerp(detailedRockMesh.position, 0.1);
            }
        }

        asteroidPoints.geometry.attributes.position.needsUpdate = true;

        // Hover
        raycaster.setFromCamera(mouse, camera);
        raycaster.params.Points.threshold = 10;

        const intersects = raycaster.intersectObject(asteroidPoints);

        if (intersects.length > 0 && label) {
            label.style.display = 'block';
            label.style.left = `${mousePX + 20}px`;
            label.style.top = `${mousePY - 20}px`;
            label.innerHTML =
                `<strong>ASTEROID #${intersects[0].index}</strong><br>STATUS: ACTIVE`;
        } else if (label) {
            label.style.display = 'none';
        }
    }

    controls.update();
    renderer.render(scene, camera);
}


window.addEventListener('resize', () => {
    camera.aspect = window.innerWidth / window.innerHeight;
    camera.updateProjectionMatrix();
    renderer.setSize(window.innerWidth, window.innerHeight);
});


loadWasm().then(() => animate());