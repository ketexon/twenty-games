if (process.argv.length !== 5) {
	console.error('Usage: node path-to-shape.js <path> <sizeX> <sizeY>');
	process.exit(1);
}

const path = process.argv[2];
const sizeX = Number(process.argv[3]);
const sizeY = Number(process.argv[4]);

const re = /M([0-9\. ]+)((L[0-9\. ]*)*)Z/;

const match = path.match(re);
if (!match) {
	console.error('Path does not match expected format');
	process.exit(1);
}

const [
	_,
	startPointString,
	deltasString
] = match;

const [startX, startY] = startPointString.split(' ').map(Number);
const deltas = deltasString.split('L').slice(1).map(s => s.split(' ').map(Number));

let outPoints = [];
let currentX = startX;
let currentY = startY;
outPoints.push([currentX, currentY]);

let centerX = currentX;
let centerY = currentY;

let minX = currentX;
let maxX = currentX;
let minY = currentY;
let maxY = currentY;

const totalPoints = deltas.length + 1;

for (const [dx, dy] of deltas) {
	currentX += dx;
	currentY += dy;

	centerX += currentX;
	centerY += currentY;

	minX = Math.min(minX, currentX);
	maxX = Math.max(maxX, currentX);
	minY = Math.min(minY, currentY);
	maxY = Math.max(maxY, currentY);

	outPoints.push([currentX, currentY]);
}

centerX /= totalPoints;
centerY /= totalPoints;

outPoints.push([startX, startY]);

// translate to center
outPoints = outPoints.map(([x, y]) => [x - centerX, y - centerY])
//scale to fit
outPoints = outPoints.map(([x, y]) => [
	x * (sizeX / (maxX - minX)),
	y * (sizeY / (maxY - minY))
]);

console.log(outPoints.map(([x, y]) => `{ ${x.toFixed(2)}, ${y.toFixed(2)} },\n`).join(""));