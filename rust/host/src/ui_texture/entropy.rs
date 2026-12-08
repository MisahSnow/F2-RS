//! Huffman-coded colour and alpha planes in compressed GUI textures.

const NEIGHBOURS: [(i32, i32, i32); 62] = [
    (0, -1, 0),
    (0, -2, 0),
    (0, -3, 0),
    (0, -4, 0),
    (0, -5, 0),
    (0, 0, -1),
    (0, -1, -1),
    (0, -2, -1),
    (0, -3, -1),
    (0, -4, -1),
    (0, -5, -1),
    (0, 0, -2),
    (0, -1, -2),
    (0, -2, -2),
    (0, -3, -2),
    (0, 0, -3),
    (0, -1, -3),
    (0, -2, -3),
    (0, 0, -4),
    (0, -1, -4),
    (0, 0, -5),
    (0, -1, -5),
    (1, -1, 0),
    (1, -2, 0),
    (1, -3, 0),
    (1, -4, 0),
    (1, 0, -1),
    (1, -1, -1),
    (1, -2, -1),
    (1, -3, -1),
    (1, -4, -1),
    (1, 0, -2),
    (1, -1, -2),
    (1, -2, -2),
    (1, 0, -3),
    (1, -1, -3),
    (1, 0, -4),
    (1, -1, -4),
    (2, -1, 0),
    (2, -2, 0),
    (2, -3, 0),
    (2, -4, 0),
    (2, 0, -1),
    (2, -1, -1),
    (2, -2, -1),
    (2, -3, -1),
    (2, -4, -1),
    (2, 0, -2),
    (2, -1, -2),
    (2, -2, -2),
    (2, 0, -3),
    (2, -1, -3),
    (2, 0, -4),
    (2, -1, -4),
    (3, -1, 0),
    (3, -2, 0),
    (3, 0, -1),
    (3, -1, -1),
    (3, -2, -1),
    (3, 0, -2),
    (3, -1, -2),
    (4, 0, 0),
];

const NUDGES: [(i32, i32, i32); 122] = [
    (-3, -5, -3),
    (-3, -5, -2),
    (-3, -5, -1),
    (-3, -3, -3),
    (-3, -3, -2),
    (-3, -3, -1),
    (-2, -5, -3),
    (-2, -5, -2),
    (-2, -5, -1),
    (-2, -5, 0),
    (-2, -3, -3),
    (-2, -3, -2),
    (-2, -3, -1),
    (-2, -3, 0),
    (-2, -1, -2),
    (-2, -1, -1),
    (-2, -1, 0),
    (-2, 0, -2),
    (-2, 0, -1),
    (-2, 0, 0),
    (-2, 1, -2),
    (-2, 1, -1),
    (-2, 1, 0),
    (-1, -5, -3),
    (-1, -5, -2),
    (-1, -5, -1),
    (-1, -5, 0),
    (-1, -3, -3),
    (-1, -3, -2),
    (-1, -3, -1),
    (-1, -3, 0),
    (-1, -3, 1),
    (-1, -1, -2),
    (-1, -1, -1),
    (-1, -1, 0),
    (-1, -1, 1),
    (-1, 0, -2),
    (-1, 0, -1),
    (-1, 0, 0),
    (-1, 0, 1),
    (-1, 1, -2),
    (-1, 1, -1),
    (-1, 1, 0),
    (-1, 1, 1),
    (-1, 3, -1),
    (-1, 3, 0),
    (-1, 3, 1),
    (0, -5, -2),
    (0, -5, -1),
    (0, -5, 0),
    (0, -3, -2),
    (0, -3, -1),
    (0, -3, 0),
    (0, -3, 1),
    (0, -1, -2),
    (0, -1, -1),
    (0, -1, 0),
    (0, -1, 1),
    (0, -1, 2),
    (0, 0, -2),
    (0, 0, -1),
    (0, 0, 1),
    (0, 0, 2),
    (0, 1, -2),
    (0, 1, -1),
    (0, 1, 0),
    (0, 1, 1),
    (0, 1, 2),
    (0, 3, -1),
    (0, 3, 0),
    (0, 3, 1),
    (0, 3, 2),
    (0, 5, 0),
    (0, 5, 1),
    (0, 5, 2),
    (1, -3, -1),
    (1, -3, 0),
    (1, -3, 1),
    (1, -1, -1),
    (1, -1, 0),
    (1, -1, 1),
    (1, -1, 2),
    (1, 0, -1),
    (1, 0, 0),
    (1, 0, 1),
    (1, 0, 2),
    (1, 1, -1),
    (1, 1, 0),
    (1, 1, 1),
    (1, 1, 2),
    (1, 3, -1),
    (1, 3, 0),
    (1, 3, 1),
    (1, 3, 2),
    (1, 3, 3),
    (1, 5, 0),
    (1, 5, 1),
    (1, 5, 2),
    (1, 5, 3),
    (2, -1, 0),
    (2, -1, 1),
    (2, -1, 2),
    (2, 0, 0),
    (2, 0, 1),
    (2, 0, 2),
    (2, 1, 0),
    (2, 1, 1),
    (2, 1, 2),
    (2, 3, 0),
    (2, 3, 1),
    (2, 3, 2),
    (2, 3, 3),
    (2, 5, 0),
    (2, 5, 1),
    (2, 5, 2),
    (2, 5, 3),
    (3, 3, 1),
    (3, 3, 2),
    (3, 3, 3),
    (3, 5, 1),
    (3, 5, 2),
    (3, 5, 3),
];

struct BitStream<'a> {
    bytes: &'a [u8],
    cursor: usize,
}

impl<'a> BitStream<'a> {
    fn new(bytes: &'a [u8]) -> Self {
        Self { bytes, cursor: 0 }
    }

    fn word(&self, index: usize) -> u32 {
        let Some(bytes) = self.bytes.get(index * 4..) else {
            return 0;
        };
        if let Some(word) = bytes.first_chunk::<4>() {
            return u32::from_be_bytes(*word);
        }
        let mut tail = [0; 4];
        tail[..bytes.len()].copy_from_slice(bytes);
        u32::from_be_bytes(tail)
    }

    fn take(&mut self, count: usize) -> u32 {
        if count == 0 {
            return 0;
        }
        let slot = self.cursor / 32;
        let offset = self.cursor % 32;
        self.cursor += count;
        let mut bits = self.word(slot) >> offset;
        if offset + count > 32 {
            bits |= self.word(slot + 1) << (32 - offset);
        }
        bits & (u32::MAX >> (32 - count))
    }
}

enum Node {
    Symbol(usize),
    Branch(usize, usize),
}

struct Codebook {
    nodes: Vec<(u32, Node)>,
    root: usize,
}

impl Codebook {
    fn from_bits(stream: &mut BitStream<'_>, count: usize) -> Self {
        let mut nodes = Vec::with_capacity(count * 2 - 1);
        let mut heap = Vec::with_capacity(count);
        for symbol in 0..count {
            let byte = stream.take(8);
            let weight = (byte & 15) << (byte >> 4);
            nodes.push((weight, Node::Symbol(symbol)));
            heap.push(symbol);
            Self::promote(&nodes, &mut heap);
        }
        while heap.len() > 1 {
            let first = Self::pop(&nodes, &mut heap);
            let second = Self::pop(&nodes, &mut heap);
            heap.push(nodes.len());
            nodes.push((
                nodes[first].0 + nodes[second].0,
                Node::Branch(first, second),
            ));
            Self::promote(&nodes, &mut heap);
        }
        Self {
            nodes,
            root: heap[0],
        }
    }

    // Equal weights promote. When both children tie, the left child is selected.
    // These rules preserve the encoder's exact symbol ordering.
    fn promote(nodes: &[(u32, Node)], heap: &mut [usize]) {
        let mut index = heap.len() - 1;
        while index > 0 {
            let parent = (index - 1) / 2;
            if nodes[heap[parent]].0 < nodes[heap[index]].0 {
                break;
            }
            heap.swap(index, parent);
            index = parent;
        }
    }

    fn pop(nodes: &[(u32, Node)], heap: &mut Vec<usize>) -> usize {
        let first = heap.swap_remove(0);
        let mut index = 0;
        while 2 * index + 1 < heap.len() {
            let left = 2 * index + 1;
            let right = left + 1;
            let child = if right < heap.len() && nodes[heap[right]].0 < nodes[heap[left]].0 {
                right
            } else {
                left
            };
            if nodes[heap[index]].0 < nodes[heap[child]].0 {
                break;
            }
            heap.swap(index, child);
            index = child;
        }
        first
    }

    fn read(&self, stream: &mut BitStream<'_>) -> usize {
        let mut index = self.root;
        loop {
            match self.nodes[index].1 {
                Node::Symbol(symbol) => return symbol,
                Node::Branch(left, right) => {
                    index = if stream.take(1) != 0 { right } else { left };
                }
            }
        }
    }
}

fn nudge(value: u16, (dr, dg, db): (i32, i32, i32)) -> u16 {
    let r = (i32::from(value >> 11) + dr).clamp(0, 31);
    let g = (i32::from((value >> 5) & 63) + dg).clamp(0, 63);
    let b = (i32::from(value & 31) + db).clamp(0, 31);
    ((r << 11) | (g << 5) | b) as u16
}

pub(super) struct Colour {
    pub width: usize,
    pub height: usize,
    pub blocks: Vec<[u8; 8]>,
}

pub(super) fn colour_plane(bytes: &[u8]) -> Option<Colour> {
    if bytes.len() < 444 {
        return None;
    }
    let mut stream = BitStream::new(bytes);
    let width = stream.take(16) as usize;
    let height = stream.take(16) as usize;
    if !(1..=8192).contains(&width)
        || !(1..=8192).contains(&height)
        || !width.is_multiple_of(4)
        || !height.is_multiple_of(4)
    {
        return None;
    }
    let indices = Codebook::from_bits(&mut stream, 256);
    let operations = Codebook::from_bits(&mut stream, NEIGHBOURS.len());
    let deltas = Codebook::from_bits(&mut stream, NUDGES.len());
    let (cols, rows) = (width / 4, height / 4);
    let mut blocks = vec![[0; 8]; cols * rows];
    for y in 0..rows {
        for x in 0..cols {
            let (operation, dx, dy) = NEIGHBOURS[operations.read(&mut stream)];
            let (first, second) = if operation == 4 {
                (stream.take(16) as u16, stream.take(16) as u16)
            } else {
                let nx = (x as i32 + dx) as usize;
                let ny = (y as i32 + dy) as usize;
                let [mut first, mut second] = if nx < cols && ny < rows {
                    super::endpoints(&blocks[ny * cols + nx])
                } else {
                    [0, 0]
                };
                if operation == 1 || operation == 3 {
                    first = nudge(first, NUDGES[deltas.read(&mut stream)]);
                }
                if operation == 2 || operation == 3 {
                    second = nudge(second, NUDGES[deltas.read(&mut stream)]);
                }
                (first.max(second), first.min(second))
            };
            let block = &mut blocks[y * cols + x];
            block[..2].copy_from_slice(&first.to_le_bytes());
            block[2..4].copy_from_slice(&second.to_le_bytes());
            if first != second {
                for pair in block[4..].as_chunks_mut::<2>().0 {
                    let a = indices.read(&mut stream) as u8;
                    let b = indices.read(&mut stream) as u8;
                    pair.copy_from_slice(&[(a & 15) | (b << 4), (a >> 4) | (b & 0xf0)]);
                }
            }
        }
    }
    Some(Colour {
        width,
        height,
        blocks,
    })
}

pub(super) fn alpha_plane(bytes: &[u8], count: usize) -> Option<Vec<[u8; 8]>> {
    if bytes.len() < 32 {
        return None;
    }
    let mut stream = BitStream::new(bytes);
    stream.take(16);
    stream.take(16);
    stream.take(4);
    stream.take(8);
    let base = Codebook::from_bits(&mut stream, 64);
    let delta = Codebook::from_bits(&mut stream, 32);
    let indices = Codebook::from_bits(&mut stream, 64);
    let operations = Codebook::from_bits(&mut stream, 32);
    let mut blocks = vec![[0; 8]; count];
    let mut left = 0;
    let mut operation = 0;
    let mut fill = 0;
    let expand = |value: i32| ((value.clamp(0, 63) * 255 + 31) / 63) as u8;
    for block in &mut blocks {
        if left == 0 {
            let symbol = operations.read(&mut stream);
            let bits = symbol & 7;
            operation = symbol >> 3;
            left = (1 << bits) + stream.take(bits) - 1;
            if operation == 2 {
                fill = stream.take(8) as u8;
            }
        } else {
            left -= 1;
        }
        match operation {
            0 => {}
            1 => block.fill(0xff),
            2 => block[..2].fill(fill),
            3 => {
                let base = base.read(&mut stream) as i32;
                let delta = delta.read(&mut stream) as i32;
                block[..2].copy_from_slice(&[expand(base + delta), expand(base - delta)]);
                let mut packed = 0_u64;
                for pair in 0..8 {
                    packed |= (indices.read(&mut stream) as u64) << (6 * pair);
                }
                block[2..].copy_from_slice(&packed.to_le_bytes()[..6]);
            }
            _ => return None,
        }
    }
    Some(blocks)
}
