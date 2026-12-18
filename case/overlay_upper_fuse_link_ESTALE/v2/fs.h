enum last_type {LAST_NORM, LAST_ROOT, LAST_DOT, LAST_DOTDOT};
#define EMBEDDED_LEVELS 2

typedef struct {
	uid_t val;
} vfsuid_t;

struct __filename_head {
	const char		*name;	/* pointer to actual string */
	int			refcnt;
	struct audit_names	*aname;
};
#define EMBEDDED_NAME_MAX	(192 - sizeof(struct __filename_head))
struct filename {
	struct __filename_head head;
	const char		iname[EMBEDDED_NAME_MAX];
};

struct delayed_call {
	void (*fn)(void *);
	void *arg;
};

struct nameidata {
	struct path	path;
	struct qstr	last;
	struct path	root;
	struct inode	*inode; /* path.dentry.d_inode */
	unsigned int	flags, state;
	unsigned	seq, next_seq, m_seq, r_seq;
	enum last_type	last_type;
	unsigned	depth;
	int		total_link_count;
	struct saved {
		struct path link;
		struct delayed_call done;
		const char *name;
		unsigned seq;
	} *stack, internal[EMBEDDED_LEVELS];
	struct filename	*name;
	const char *pathname;
	struct nameidata *saved;
	unsigned	root_seq;
	int		dfd;
	vfsuid_t	dir_vfsuid;
	umode_t		dir_mode;
} __randomize_layout;

struct fuse_inode_1 {
	u8 inode[560];
	u64 nodeid;
	u64 nlookup;
	void *forget;
	u64 i_time;
};

struct fuse_inode_state {
	u8 reserved[720];
	unsigned long state;
};

struct fuse_dentry
{
	u64 time;
	u64 epoch;
};

struct fuse_entry_out {
	uint64_t	nodeid;		/* Inode ID */
	uint64_t	generation;	/* Inode generation: nodeid:gen must
					   be unique for the fs's lifetime */
	uint64_t	entry_valid;	/* Cache timeout for the name */
	uint64_t	attr_valid;	/* Cache timeout for the attributes */
	uint32_t	entry_valid_nsec;
	uint32_t	attr_valid_nsec;
	char attr[]; 	//struct fuse_attr attr;
};

