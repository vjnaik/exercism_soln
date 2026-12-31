"""Hamming Distance function for DNA/RNA"""

def distance(strand_a: str, strand_b: str) -> int:
    """Calculate the Hamming distance:
       1. Check for equal lengths
       2. Check for unequal elements, if equal length
       3. Return number of unequal elements"""
    
    count: int = 0
    
    if len(strand_a) != len(strand_b):
        raise ValueError("Strands must be of equal length.")

    for i, strand in enumerate(strand_a):
        if strand != strand_b[i]:
            count += 1

    return count